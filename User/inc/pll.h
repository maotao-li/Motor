#ifndef __ROTOR_INF_H__
#define __ROTOR_INF_H__

#include "emf.h"
//typedef struct {
//                 float  Input;
//	               float  Ts;
//	               PI_str LF_1;  //环路滤波器1
//	               PI_str LF_2;  //环路滤波器2
//	               float  Theta1;
//	               float  Theta2;
//	               float  We_est;
//	               float  Theta_est;
//	               void (*cal)();
//}DPLL_str;
//void DPLL_cal(DPLL_str *);
//#define DPLL_DEFAULTS { \
//                      0,\
//	                    0,\
//	                    {0,0,0,0,0},\
//						{0,0,0,0,0},\
//						0,0,\
//						0,0,\
//						(void (*)())DPLL_cal\
//                     }


typedef struct {
                 float  Input;
	               float  Ts;
	               PI_str LF;  
	               float  We_est;
	               float  Theta_est;
	               void (*cal)();
}PLL_str;

#define PLL_DEFAULTS { \
                       0,\
                       0,\
                       {0,0,0,0,0},\
											 0,0,\
											 (void (*)())PLL_cal\
                     }


void PLL_cal(PLL_str *);
										 
#endif

