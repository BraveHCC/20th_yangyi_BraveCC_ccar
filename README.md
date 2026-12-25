# 20th_yangyi_BraveCC_offroad

第二十届全国大学生智能汽车竞赛 · 室外挑战赛 · **极速越野组别** 参赛车辆控制代码。

车辆是一辆**四轮后驱越野车**：摄像头（总钻风 MT9V03X）做图像循迹、GNSS（泰斗 TAU1201）沿预设点位跑图、BMX055 做航向与姿态、编码器做速度闭环，转向由舵机、驱动由直流电机完成。定位采用「纯惯导积分 / 分块锚定 / 双源置信圆融合」三套方案，比赛按「科目一 / 科目二（锥桶）/ 科目三（坡道·颠簸·桥洞）/ 纯惯导」分策略运行。

- 主控平台：Infineon AURIX **TC264D**（双核 TriCore）
- 底层库：逐飞（SEEKFREE）TC264 开源库 **V3.3.0** + Infineon iLLD（TC26B）
- 开发环境：AURIX Development Studio（ADS），Tasking 编译器
- 工程名称：`YangYi15`
- 代码语言：C（C99）

> 本仓库根目录是一个 **ADS 工作区**：`YangYi15/` 是工程本体，`.metadata/` 是 Eclipse 工作区缓存（体积大、含本机绝对路径，已通过 `.gitignore` 排除），`工程説明.txt` 是 7.1～7.14 的调车日志。

---

## 一、系统总体结构

```
   ┌───────────────┐  I2C    ┌──────────────┐
   │   BMX055 IMU  │ ──────► │              │   2ms  ▸ 姿态/航向解算
   └───────────────┘         │              │
   ┌───────────────┐  8bit+  │              │   20ms ▸ 图像循迹（可随时启停）
   │ MT9V03X 摄像头│ ──DMA──►│              │
   └───────────────┘ VSYNC   │   AURIX      │   10ms ▸ 方向控制 + 舵机
   ┌───────────────┐ UART3   │   TC264D     │
   │ TAU1201 GNSS  │ ──────► │  (CPU0/CPU1) │   50ms ▸ 编码器 + 惯导定位 + 电机闭环
   └───────────────┘ 115200  │              │
   ┌───────────────┐ TIM2    │              │   PWM 300Hz  ▸ 转向舵机
   │   正交编码器  │ ──────► │              │   PWM 5kHz   ▸ 驱动电机 + DIR
   └───────────────┘         │              │
   ┌───────────────┐ PWM×6   │              │   IPS200 并口 ▸ 菜单/调参/点位图
   │ 小飞象 X6F 接收│ ──────► │              │   UART0       ▸ 无线串口（VOFA+）
   └───────────────┘         └──────────────┘
```

**双核分工**

| 核 | 职责 | 入口 |
| --- | --- | --- |
| CPU0 | 系统初始化、主循环：菜单交互、IPS 刷屏、GNSS 数据解析与实时坐标换算 | `user/cpu0_main.c` → `my_init()` |
| CPU1 | 外设初始化（BMX055、MT9V03X），之后主循环留空——图像与姿态处理全部在中断中完成 | `user/cpu1_main.c` → `my_bmx_init()`、`mt9v03x_init()` |

**中断与节拍**（`user/isr.c` + `user/isr_config.h`）

| 中断 | 周期 | 服务核 | 优先级 | 处理内容 |
| --- | --- | --- | --- | --- |
| `CCU60_CH0` | 10 ms | CPU0 | 2 | 按 `subject_flag` 分发科目控制函数，算舵机占空比并输出 |
| `CCU60_CH1` | 2 ms | CPU1 | 5 | BMX055 姿态解算、yaw 累积、陀螺零漂修正、掉头区 yaw 积分 |
| `CCU61_CH0` | 20 ms | CPU0 | 3 | 摄像头图像处理与搜线（桥洞段才 `pit_enable`） |
| `CCU61_CH1` | 50 ms | CPU0 | 4 | 编码器读数 → 滤波 → 纯惯导位置更新 → 电机速度闭环 |
| `ERU CH3/CH7` | 外部 | CPU0 | 43 | 摄像头 VSYNC → `camera_vsync_handler()` |
| `ERU CH1/CH5` | 外部 | CPU0 | 41 | ToF 模块 INT（预留） |
| `DMA CH5` | DMA | CPU0 | 60 | 摄像头采集完成 → `camera_dma_handler()` |
| `UART1 RX` | 字节 | CPU1 | 17 | 摄像头参数配置回传 |
| `UART3 RX` | 字节 | CPU0 | 20 | GNSS 数据接收 |

> PIT 的优先级被配置在 2～5，而串口（10～21）、外部中断（40～43）、DMA（60）都更高，因此在开启中断嵌套的前提下，通信与图像 DMA 可以抢占定时中断。

---

## 二、控制链路

```
点位表 (Point / Point_1 / Point_2 / Point_3 / Point_GuanDao)
        │  当前目标点 (goal_number)
        ▼
距离 + 方位角 ──► 与当前航向 yaw 求差 ──► 角度误差
        │                                     │
        │                          position_PID(&PID_steer, err) × 角度系数
        │                                     ▼
        │                            servo_steer_duty（限幅 RIGHT_MAX~LEFT_MAX）
        │                                     ▼
        │                             10 ms 输出到舵机 PWM
        │
        └─► 目标点类型 point_type 决定目标速度 goal_speed
                    ▼
        增量式 PID 速度闭环（50 ms）──► speed_pwm ──► 电机 PWM + 方向引脚
```

- **切点判据**：默认 `distance <= distance_range`（1.5 m）即切下一个点；锥桶段用 0.5～1.0 m，桥洞段用纵向距离差判据。
- **角度系数自适应**：距目标点 1 m 内时，角度→占空比系数在 `Angle_2_Duty_MIN`(10) 与 `Angle_2_Duty_MAX`(40) 之间线性插值，避免近点抖动。
- **图像与 GNSS 融合转向**：桥洞段 `camera_flag=1` 时，舵机占空比取图像转向与 GNSS 转向的 50/50 加权。
- **保护**：科目二"PWM 已给大但车没动且跑出场地范围"、科目三"车身横滚超 100°"都会立即清零输出并置 `run_flag=0`，主循环显示 `PROTECT!!!`。

---

## 三、目录结构

```
A_workplace_ccar/            ← 仓库根（ADS 工作区）
├── YangYi15/                ← 工程本体
│   ├── code/                ← 自研应用层
│   │   ├── tracking/        ← 循迹核心：控制策略、图像、点位、定位、方位角计算
│   │   ├── speed_control/   ← 编码器滤波与电机速度闭环（分科目策略）
│   │   ├── BMX055/          ← 六轴/九轴 IMU 驱动 + 四元数姿态解算
│   │   ├── PID/             ← 位置式 / 增量式 PID
│   │   ├── my_math_function/← 自研快速数学库（sin/cos/sqrt/pow/atan2）
│   │   ├── communication/   ← 小飞象遥控、无线串口、VOFA+ 虚拟示波器
│   │   ├── UI/              ← IPS200 显示、按键、多级菜单、Flash 存参、虚拟点位图
│   │   ├── Init_parameters/ ← 总初始化与引脚宏
│   │   └── my_test.c/.h     ← 调车期的实验函数（斯坦利、掉头、纯惯导、舵机标定）
│   ├── user/                ← 双核主函数、中断向量与优先级配置
│   ├── libraries/           ← 逐飞 TC264 开源库 + Infineon iLLD
│   ├── Lcf_Tasking_Tricore_Tc.lsl、.cproject、.project
│   ├── 推荐IO分配.txt / 尽量不要使用的引脚.txt（逐飞参考文档）
│   └── 删除临时文件.bat
├── 工程説明.txt              ← 调车日志（7.1～7.14 的问题与结论）
└── README.md
```

---

## 四、各模块说明

### 1. `code/tracking/` —— 循迹与定位核心

| 文件 | 说明 |
| --- | --- |
| `control.c/.h` | **方向控制总入口**。`Direction_Control()` 普通 GPS 循迹；`Direction_Control_Two()` 科目二（锥桶，结合 IMU 判断锥桶左右）；`Direction_Control_Three()` 科目三（坡道/颠簸/桥洞，按点类型切换摄像头与限速）；`Direction_Control_One_gps()` 纯 GPS 绕锥桶测试；`Direction_Control_One_drift()` 科目一往返跑（函数体当前整体注释，属留桩）；`let_go()` 发车：确定原点、置 `run_flag=1`、开编码器闭环。舵机中值/左右极限（4550 / 5580 / 3520，300 Hz PWM 占空比）也定义在此。 |
| `my_camera.c/.h` | **图像循迹**。`contrast_stretch()` 按 2%/98% 分位做对比度拉伸；`erzhihua_thres()` 用"当前像素+上下左右四邻域都大于阈值 `thres`"的十字与判据做二值化（默认 15，菜单可调）；`blacken_border()` 抹掉黑边；`camera_tracking_seed()` 以 70 行为种子行、向左右生长找边界，种子丢失时在 ±25 像素内重新捕获，再按三行预瞄点的加权横坐标算出 `camera_steer_duty`。 |
| `site_to_xy.c/.h` | **经纬度 → 平面坐标**。以发车点为原点，等距投影换算成米（`R·Δλ·cosφ`、`R·Δφ`），维护 5 套点位表（普通 / 科目一 / 科目二 / 科目三 / 惯导，单表上限 `TOTAL_NUM_MAX = 25` 点）与 `point_type` 类型标记；`ref_define()` 确定原点，`gpsToXY()` 实时换算本车坐标。 |
| `My_Position.c/.h` | **定位融合三件套**：`pure_imu_position()` 用编码器增量按 9260.55 counts/m 换算里程、结合航向做纯惯导积分；`Block_Position()` 分块锚定（跨区块时用 GPS 值重置累积量）；`Kalman_Position()` 把 GPS 与惯导两源位置按"置信圆"求交融合。`My_Position_Plan` 宏切换纯惯导/分块方案。 |
| `Direction_control_calculation.c/.h` | 方位角与角度误差计算：`my_get_two_points_azimuth()` 返回以 Y 轴正方向起、顺时针为正的方位角（atan2 查表实现）；`direction_control_calculation()` 归一化角度差到 (−180,180]，左转正、右转负。 |
| `GPStracking_func.c/.h` | 两点距离（快速开方）与方位角基础函数，另定义 `normal_speed` / `low_speed` / `high_speed` / `goal_speed` 等速度目标量。 |

### 2. `code/speed_control/` —— 速度闭环

| 文件 | 说明 |
| --- | --- |
| `speed_control.c/.h` | 编码器测速 + 电机闭环。含 3 点滑动平均 `move_filter()`（顺带处理正负跳变清零）、指数滤波 `encoder_ema_filter()`；`motor_control()` 按 `speed_control_flag` 选策略：**科目一** PWM 限幅 0~4500、增量限幅 250（抑制起步过流）；**科目二** 0~8000、增量 220，检测到大误差减速时把增量限幅放到 1500 换取刹车响应；**科目三** ±6000，按误差分 220 / 500 / 1500 三段；**通用/科目四** ±5000、增量 250。另有 `speed_reach()` 简易升降速与 `speed_test()` 交互式调参界面。 |

### 3. `code/BMX055/` —— 姿态与航向

| 文件 | 说明 |
| --- | --- |
| `BMX055.c/.h` | 加速度/陀螺/磁力计三合一的 I2C 驱动，量程与带宽寄存器配置、原始值换算（陀螺 1000°/s、加速度 4 g），对外给出 `pitch/roll/yaw`、三轴角速度与 `Get_Car_Angle()`、`Get_Car_GYRO()`。 |
| `Attitude_Calculation.c/.h` | 四元数姿态解算（采样 500 Hz，与 2 ms 中断一致），陀螺积分 + 加速度计校正，输出欧拉角与角速度；含 `Quaternion_init()` 初始化机械零点。 |

### 4. `code/PID/`、`code/my_math_function/` —— 算法基础

| 文件 | 说明 |
| --- | --- |
| `pid.c/.h` | `PID_struct` 通用结构 + `PID_Init()`；`position_PID()` 位置式（转向用，自带积分累加）；`increment_PID()` 增量式（电机用，`increment_PID_limitValue` 可在线改增量限幅，这是分科目刹车响应的关键旋钮）。 |
| `math_fun.c/.h` | **自研快速数学库**：`fast_sin_dp_1e7()` / `fast_cos_dp_1e7()` / `fast_sincos_dp_1e7()` 用范围归约 + 象限映射 + 9/8 阶多项式（fma 累加，精度约 1e-7）；`fast_sqrt()` 为 Quake III 快速开方 + 一次牛顿迭代；`fast_pow()` 二进制快速幂；`atan2_tab_calc()` 查表求反正切（1000 点 LUT）。高频坐标变换与惯导积分都走这套函数以压低耗时。 |

### 5. `code/communication/` —— 遥控与调试链路

| 文件 | 说明 |
| --- | --- |
| `dumborc.c/.h` | 小飞象 X6F 六通道接收机的软件 PWM 解码：`x6f_scan()` 在每个通道高电平期间计数、下降沿存值；`dum_steer_control()`、`dum_motor_control()` 把通道量映射成舵机占空比与电机 PWM，用于纯手动调试/挪车。 |
| `my_transfer.c/.h` | VOFA+ **JustFloat** 协议输出（小端 float + `00 00 80 7F` 帧尾）与逐飞虚拟示波器接口，可把任意变量发到上位机看波形（`JustFloat_Test()` 目前未接入调用）。 |
| `my_wireless.c/.h` | 无线串口打包发送点位表 / 地图点，配合上位机观察跑图轨迹；注意 `wireless_uart_init()` 在初始化里被注释，若要使用需先打开。 |

### 6. `code/UI/` —— 人机交互与参数持久化

| 文件 | 说明 |
| --- | --- |
| `Menu.c/.h` | 多级菜单主体（约 2000 行）。主菜单含 `Point_Save`（采点）、`Virtual_point`（点位图）、`Run_Parameter`（跑车参数）、`Camera`/`Camera_Enable`（图像与阈值）、`bmx_correct`/`bmx_reset`/`BMX_INIT`（陀螺零漂与零点）、`ALL_Flash_Read`（一键读参）、`increment`（增量限幅）、`Go go go!`（发车）。采点页可选点类型：`Normal`/`Low`/`High`/`DiaoTou`/`WU`/`2zhuitong`/`3PoDao`/`3DianBo`/`3Camera`，并支持存 Flash / 从 Flash 读回。 |
| `virtual_point.c/.h` | **赛道俯视图**：把 XY 点位按 `K_x=0.1 m/px`（约 24 m 视野）、`K_y=0.46875 m/px`（约 150 m 视野）映射到 320×240 屏，Y 轴翻转，四角点夹紧，边跑边看车在赛道上的位置。 |
| `my_flash.c/.h` | Flash 分页存储：page0～4 分别存普通/科目一/科目二/科目三/惯导的点位坐标，page5 存跑车参数，page6 存摄像头参数，配套读、写、全读接口。 |
| `key.c/.h` | 五向按键 + 3 路拨动/自锁开关扫描（20 ms 消抖，长按识别），返回 1～5 的键码；`keys_control()` 负责菜单态与跑车态的按键分发。 |
| `ips_show.c/.h` | IPS200 屏显示封装：实时坐标、点位表列表、整型/浮点定宽打印。 |

### 7. `code/Init_parameters/` —— 初始化

| 文件 | 说明 |
| --- | --- |
| `my_init.c/.h` | 总初始化：上电延时、按键/BEEP/舵机/电机方向/PWM/编码器/GNSS、四套 PID 参数、四个 PIT 周期（2/10/20/50 ms）、IPS200 并口屏；`my_bmx_init()` 单独给 CPU1 调用。引脚宏也集中在此（`STEER`、`MOTOR`、`MOTOR_DIR`、寻线起始行、差比和阈值等）。 |

### 8. `code/my_test.c/.h` —— 调车实验区

存放比赛间隙试写的控制函数与全局测试量：`Direction_Control_GuanDao_6_30()`（纯惯导跑图，ISR 中作为科目四被调用）、`Direction_Control_Straight()`、`Direction_Control_GuanDao()`、`Direction_Control_test()`、`steer_adjust()`（舵机标定）、`BoMa_test()`（拨码测试），以及 Stanley 参数 `Stanley_k`、掉头区 `yaw_delta`、锥桶高低速 `speed_ZhuiTong_H/L` 等。

### 9. `user/` —— 启动与中断

| 文件 | 说明 |
| --- | --- |
| `cpu0_main.c` | 上电后 `my_init()`，主循环里按 `run_flag`/`protect_flag` 决定显示菜单还是 `PROTECT!!!` 提示；`gnss_flag` 到来时解析 GNSS 并换算坐标，随后刷新目标点序号、航向、距离，以及 GPS / 纯惯导 / 加权（惯导×0.7 + GPS×0.3）三组坐标。 |
| `cpu1_main.c` | CPU1 只做 `my_bmx_init()` 与 `mt9v03x_init()`，主循环留空（历史上曾在此跑图像，现已移到 20 ms 中断）。 |
| `isr.c` | 全部中断服务函数：4 个 PIT、ERU、DMA、UART0～3 的收发与错误中断。 |
| `isr_config.h` | 中断服务核与优先级（PIT 2～5、串口 10～21、EXTI 40～43、DMA 60），**所有优先级必须互不相同**。 |

---

## 五、引脚分配

| 功能 | 引脚 | 备注 |
| --- | --- | --- |
| 转向舵机 | `ATOM0_CH2` / `P33_11` | 300 Hz PWM，中值 4550、左限 5580、右限 3520（0～10000 占空比） |
| 驱动电机 PWM | `ATOM0_CH0` / `P21_2` | 5 kHz，限幅随科目变化（4500～8000） |
| 电机方向 | `P21_5` | 高电平正转 |
| 编码器 | `TIM2_ENCODER`：`P33_7` / `P33_6` | 正交解码，50 ms 读取一次并清零 |
| 摄像头 | 逐飞 MT9V03X 并行口 + VSYNC/PCLK | PCLK 走 ERU 触发 DMA |
| GNSS | `UART3` | 115200，TAU1201 |
| 摄像头配置串口 | `UART1` | 中断服务核为 CPU1 |
| 五向按键 | `P22_0` 上 / `P22_1` 下 / `P22_2` 中 / `P22_3` 右 / `P23_1` 左 | 上拉，低有效 |
| 拨动/自锁开关 | `SW1`=`P15_8`，`SW2`=`P20_14`，`SW3`=`P20_8` | 功能切换 |
| 蜂鸣器 | `P00_9` | 指示高速/低速/图像状态 |
| 小飞象接收机 | `CH1`～`CH6`：`P20_13`、`P20_12`、`P20_11`、`P20_10`、`P20_6`、`P20_7` | 软件 PWM 解码 |
| IPS200 屏 | 并口 8 位（逐飞库默认配置） | 320×240 |

---

## 六、编译与烧录

1. 安装 **AURIX Development Studio**（含 Tasking 编译器）。
2. `File → Import → General → Existing Projects into Workspace`，**工作区目录选本仓库根目录**，导入工程 `YangYi15`。
3. 选中工程 `Build`，首次编译会在 `YangYi15/` 下生成 `Debug/`（已被 `.gitignore` 排除，克隆后不存在属正常）。
4. 连接 DAP miniWiggler，`Run → Debug` 下载调试；或直接烧 `.hex` 上车。

## 七、上车流程

1. 上电后进入主菜单，先在 `Point_Save` 页以发车点为原点逐点采集赛道点位，并给每个点标类型（减速/加速/掉头/锥桶/坡道/颠簸/桥洞）。
2. 用 `Virtual_point` 页看点位图，确认点位分布与赛道形状一致。
3. 在 `Run_Parameter`、`Camera` 页调好速度、PID、图像阈值；`ALL_Flash_Read` 可一键从 Flash 恢复上次参数。
4. 发车时选 `Go go go!`，程序执行 `ref_define()` 定原点、`run_flag=1`，主循环自动关闭菜单，控制权交给 10 ms 中断。
5. 科目切换靠 `subject_flag`（1 科目一 / 2 科目二 / 3 科目三 / 4 纯惯导 / 其他为普通 GPS 循迹），由菜单设置。

## 八、说明与注意事项

- **源码编码**：工程默认 GBK，`code/tracking/control.c`、`code/tracking/my_camera.c`、`code/my_test.c` 在 `.settings` 中被标记为 UTF-8。**不要整目录批量转码**，否则中文注释会乱码。
- **未完成/留桩部分**：科目一往返跑 `Direction_Control_One_drift()` 函数体整体注释；`Direction_Control_One_gps()`、`Direction_Control_Straight()`、`BoMa_test()` 等属测试函数，未接入正式流程；无线串口 `wireless_uart_init()` 与 `JustFloat_Test()` 保留但未启用。
- **第三方库**：`libraries/zf_*` 为成都逐飞科技 TC264 开源库（GPL3.0），`libraries/infineon_libraries` 为 Infineon iLLD（TC26B），版权与许可归各自作者，修改时请保留原始声明。
- **`.metadata/`** 是 Eclipse 工作区缓存（约 175 MB，含本机绝对路径），不入库；换机器后重新 Import 即可。
- **调车日志** `工程説明.txt` 记录了 7.1～7.14 每天的问题与结论（如"纯惯导和纯 GPS 的加减速判断条件不够合理""桥洞函数不清楚"等），保留作为迭代过程参考。
