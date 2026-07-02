/*
 * param.h
 *
 *  Created on: 2019年10月20日
 *      Author: SongtaoLi
 */

#ifndef __PARAM_H_
#define __PARAM_H_

#include "DSP2833x_Device.h"     // DSP2833x Headerfile Include File

/*===========数据类型定义=======================*/
#ifndef DATA_TYPES

typedef char               s8;
typedef unsigned char      u8;
typedef int                s16;
typedef long               s32;
typedef long long          s64;
typedef unsigned int       u16;
typedef unsigned long      u32;
typedef unsigned long long u64;
typedef float              f32;
typedef long double        f64;
#endif

#ifndef __PI_STR__
#define __PI_STR__
typedef struct {
                   float Kp;
	               float Ki;
	               float err;
	               float IntVal;
	               float Out;
}PI_str;
#endif

/*=============通用常量定义===================*/
#ifndef PI
  #define PI             3.14159265358979f
#endif
#ifndef BI_PI
  #define BI_PI          6.28318531f
#endif
#ifndef SQRT2
  #define SQRT2          1.4142136f
#endif
#ifndef SQRT3
  #define SQRT3          1.7320508f
#endif
#ifndef ONE_DIV_SQRT3
  #define ONE_DIV_SQRT3  0.5773503f
#endif
#ifndef ONE_THIRD
  #define ONE_THIRD      0.3333333f
#endif
#ifndef TWO_THIRD
  #define TWO_THIRD      0.6666667f
#endif
#ifndef INV_SQRT3
  #define INV_SQRT3      0.5773502692f
#endif

/*=============永磁电机参数===============*/
#define RS        2.1         //2.3 1.95  2.124f  2.4
//#define LD        0.02155      // 0.02155f
//#define LQ        0.04865f     //0.03665f
#define LD        0.07f     //
#define LQ        0.27f      //0.223 0.207f 0.187f;
#define PHIF      0.725f      //0.709 0.7158 0.712
#define NP        2.0f        //

#define Vdead    0.815789f


#endif /* PARAM_H_ */
