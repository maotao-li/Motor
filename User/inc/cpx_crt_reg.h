#ifndef __CPX_CRT_REG_H__
#define __CPX_CRT_REG_H__

#include "math.h"
#include "param.h"
/*****PID模式 枚举体声明*****/




//pid参数结构
typedef struct{
                float idError,iqError;
                float id_pout,iq_pout;
                float idExp,iqExp;
                float iExpKp;
                float idExpP,iqExpP;
                float id_iout,iq_iout;
                float id_sum,iq_sum;
                
                float idRef,idFdb;
                float iqRef,iqFdb;
                float Kd;
                float We;
                float Ld;
                float Lq;
                float R;
                float Ts;
                float Outd,Outq;
                void (*init)();
                void (*cal)();
              }cur_reg_str;

#define CUR_REG_DEFAULTS   {\
	                    0,0,\
						0,0,\
						0,0,\
						0,\
						0,0,\
						0,0,\
						0,0,\
						0,0,\
                        0,0,\
                        0,\
                        0,\
                        0,\
                        0,\
                        0,\
						0,\
                        0,0,\
						(void (*)()) cur_reg_init_4,\
						(void (*)()) cur_reg_cal_4,\
					   }

void cur_reg_cal_4(cur_reg_str * Str);
void cur_reg_init_4(cur_reg_str * Str);
	
#endif  //end of pid.h 
