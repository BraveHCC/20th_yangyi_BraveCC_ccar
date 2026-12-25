/*
 * math_fun.h
 *
 *  Created on: 2025年1月15日
 *      Author: h-cc
 */

#ifndef CODE_MY_FUNCION_MATH_FUN_H_
#define CODE_MY_FUNCION_MATH_FUN_H_

#include "zf_common_headfile.h"

#define LIMIT(value, min, max) (((value) < (min)) ? (min) : (((value) > (max)) ? (max) : (value)))
#define Deg2Rad(deg) ((deg) * 3.14159265358979323846f / 180.0f)
#define RAD2Deg(rad) ((rad) * 180.0f / 3.14159265358979323846f)

#define M_PI        3.14159265358979323846f
#define M_PI_2      1.57079632679489661923f
#define M_PI_4      0.7853981633974483f
#define LUT_NUM     1000
#define LUT_MAX_IDX (LUT_NUM - 1)
#define RAD_SCALE   573.0f
#define INV_RAD     (1.0f / RAD_SCALE)

// 范围归约常量 (双精度)
#define INV_PI2     0.15915494309189533577  // 1/(2π)
#define PI2_HI      6.28318530717958623200
#define PI2_LO      1.984187159361080883e-16
#define PI_HALF_HI  1.57079632679489661923   // π/2 高位
#define PI_HALF_LO  6.12323399573676603587e-17 // π/2 低位
#define PI_QUART    0.78539816339744830962   // π/4

// 多项式系数 (精度 1e-7)
static const double SIN_C3 = -1.66666666666666307295e-01;
static const double SIN_C5 =  8.33333333332248946124e-03;
static const double SIN_C7 = -1.98412698298579493134e-04;
static const double SIN_C9 =  2.75573137070700676789e-06;

static const double COS_C0 =  1.00000000000000000000;
static const double COS_C2 = -4.99999999999999944489e-01;
static const double COS_C4 =  4.16666666666666019037e-02;
static const double COS_C6 = -1.38888888888741095749e-03;
static const double COS_C8 =  2.48015872894767294178e-05;

// ====================== 独立 SIN 函数 ======================
inline double fast_sin_dp_1e7(double x) {
    // 1. 范围归约到 r ∈ [-π, π]
    double kf = round(x * INV_PI2);
    double r = (x - kf * PI2_HI) - kf * PI2_LO;

    // 2. 奇函数处理: sin(-x) = -sin(x)
    int sign = 1;
    if (r < 0) {
        r = -r;
        sign = -1;
    }

    // 3. 象限处理 (q ∈ [0, 3])
    double qf = r * (2.0 / M_PI);
    int32_t q = (int32_t)qf;
    q &= 0x3;  // q = q % 4

    // 4. 映射到第一象限 [0, π/2]
    double y = r;
    if (q == 1 || q == 2) {
        // 修正映射：y ∈ [0, π/2] → [π/2, 0] 的对称映射
        double delta = y - PI_HALF_HI;
        y = PI_HALF_HI - delta;
        // 添加低位补偿
        y += PI_HALF_LO;
    }

    // 5. 进一步映射到 [0, π/4]
    int swap = (y > PI_QUART);
    double z = swap ? (PI_HALF_HI - y) + PI_HALF_LO : y;

    // 6. 多项式计算
    double z2 = z * z;
    double z4 = z2 * z2;

    // Sin 多项式: S9*z2 + S7, S5*z2 + S3
    double sin_poly_val = fma(
        fma(SIN_C9, z2, SIN_C7),
        z4,
        fma(SIN_C5, z2, SIN_C3)
    );
    double sin_val = fma(z2 * z, sin_poly_val, z);

    // Cos 多项式: C8*z2 + C6, C4*z2 + C2
    double cos_poly_val = fma(
        fma(COS_C8, z2, COS_C6),
        z4,
        fma(COS_C4, z2, COS_C2)
    );
    double cos_val = fma(z2, cos_poly_val, COS_C0);

    // 7. 交换和符号处理
    double result = swap ? cos_val : sin_val;

    // 象限符号表: [0,1,2,3] -> [1,1,-1,-1]
    const double sin_sign_table[4] = {1.0, 1.0, -1.0, -1.0};
    return sign * sin_sign_table[q] * result;
}

// ====================== 独立 COS 函数 ======================
inline double fast_cos_dp_1e7(double x) {
    // 1. 范围归约到 r ∈ [-π, π]
    double kf = round(x * INV_PI2);
    double r = (x - kf * PI2_HI) - kf * PI2_LO;
    r = fabs(r);  // cos 是偶函数

    // 2. 象限处理 (q ∈ [0, 3])
    double qf = r * (2.0 / M_PI);
    int32_t q = (int32_t)qf;
    q &= 0x3;  // q = q % 4

    // 3. 映射到第一象限 [0, π/2]
    double y = r;
    if (q == 1 || q == 2) {
        // 修正映射：y ∈ [0, π/2] → [π/2, 0] 的对称映射
        double delta = y - PI_HALF_HI;
        y = PI_HALF_HI - delta;
        // 添加低位补偿
        y += PI_HALF_LO;
    }

    // 4. 进一步映射到 [0, π/4]
    int swap = (y > PI_QUART);
    double z = swap ? (PI_HALF_HI - y) + PI_HALF_LO : y;

    // 5. 多项式计算
    double z2 = z * z;
    double z4 = z2 * z2;

    // Cos 多项式: C8*z2 + C6, C4*z2 + C2
    double cos_poly_val = fma(
        fma(COS_C8, z2, COS_C6),
        z4,
        fma(COS_C4, z2, COS_C2)
    );
    double cos_val = fma(z2, cos_poly_val, COS_C0);

    // Sin 多项式: S9*z2 + S7, S5*z2 + S3
    double sin_poly_val = fma(
        fma(SIN_C9, z2, SIN_C7),
        z4,
        fma(SIN_C5, z2, SIN_C3)
    );
    double sin_val = fma(z2 * z, sin_poly_val, z);

    // 6. 交换和符号处理
    double result = swap ? sin_val : cos_val;

    // 象限符号表: [0,1,2,3] -> [1,-1,-1,1]
    const double cos_sign_table[4] = {1.0, -1.0, -1.0, 1.0};
    return cos_sign_table[q] * result;
}

// ====================== 联合计算函数 ======================
inline void fast_sincos_dp_1e7(double x, double* sin_out, double* cos_out) {
    // 1. 范围归约到 r ∈ [-π, π]
    double kf = round(x * INV_PI2);
    double r = (x - kf * PI2_HI) - kf * PI2_LO;
    double abs_r = fabs(r);

    // 2. 象限处理 (q ∈ [0, 3])
    double qf = abs_r * (2.0 / M_PI);
    int32_t q = (int32_t)qf;
    q &= 0x3;  // q = q % 4

    // 3. 映射到第一象限 [0, π/2]
    double y = abs_r;
    if (q == 1 || q == 2) {
        // 修正映射：y ∈ [0, π/2] → [π/2, 0] 的对称映射
        double delta = y - PI_HALF_HI;
        y = PI_HALF_HI - delta;
        // 添加低位补偿
        y += PI_HALF_LO;
    }

    // 4. 进一步映射到 [0, π/4]
    int swap = (y > PI_QUART);
    double z = swap ? (PI_HALF_HI - y) + PI_HALF_LO : y;

    // 5. 多项式计算 (共享中间结果)
    double z2 = z * z;
    double z4 = z2 * z2;

    // Sin 多项式
    double sin_poly = fma(
        fma(SIN_C9, z2, SIN_C7),
        z4,
        fma(SIN_C5, z2, SIN_C3)
    );
    double sin_val = fma(z2 * z, sin_poly, z);

    // Cos 多项式
    double cos_poly = fma(
        fma(COS_C8, z2, COS_C6),
        z4,
        fma(COS_C4, z2, COS_C2)
    );
    double cos_val = fma(z2, cos_poly, COS_C0);

    // 6. 交换结果
    double final_s = swap ? cos_val : sin_val;
    double final_c = swap ? sin_val : cos_val;

    // 7. 符号处理
    const double sin_sign_table[4] = {1.0, 1.0, -1.0, -1.0};
    const double cos_sign_table[4] = {1.0, -1.0, -1.0, 1.0};

    // 应用原始符号 (sin是奇函数)
    int sign = (r < 0) ? -1 : 1;

    *sin_out = sign * sin_sign_table[q] * final_s;
    *cos_out = cos_sign_table[q] * final_c;
}



//自定义绝对值函数
//对于双进度下float和double可用
inline double fast_abs(double x) {
    union {
        double d;
        uint64_t u;
    } tmp;
    tmp.d = x;
    tmp.u &= 0x7FFFFFFFFFFFFFFF;
    return tmp.d;
}


//自定义pow函数
// 快速幂算法（迭代版）
inline float fast_pow(float x,int k)
{
    if (k == 0) return 1.0;

      // 处理负指数
      uint32_t exp = (k < 0) ? -k : k;
      float result = 1.0;

      // 快速幂迭代
      while (exp) {
          if (exp & 1) result *= x;
          x *= x;
          exp >>= 1;
      }

      return (k < 0) ? 1.0f / result : result;
}
/*自定义sqrt函数
 * 快速平方根（Quake III 算法）
                     */
inline float fast_sqrt(float x)
{
    if (x < 0.0) return 0.0; // 处理负数
      if (x == 0.0) return 0.0;

      // 快速反平方根近似
      float xf = (float)x; // 使用float提高速度
      uint32_t i;
      float x2 = xf * 0.5f;
      float y = xf;

      // 位操作近似
      i = *(uint32_t*)&y;
      i = 0x5f3759df - (i >> 1);
      y = *(float*)&i;

      // 牛顿迭代（1次足够）
      y = y * (1.5f - (x2 * y * y));

      return (xf * y); // 转换为double
 }

float atan2_tab_calc(float y, float x);
//float func_pow(float x,int k);
//float func_sqrt(float x);
double func_cos(double x);
double func_sin(double x);


#endif /* CODE_MY_FUNCION_MATH_FUN_H_ */
