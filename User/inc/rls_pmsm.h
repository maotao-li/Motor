/*
 * rls_pmsm.h
 *
 *  Created on: 2020年11月24日
 *      Author: SongtaoLi
 */

#ifndef USER_INC_RLS_PMSM_H_
#define USER_INC_RLS_PMSM_H_

#include "matrix.h"

typedef struct {
                   float THETA[2];      //被观测值
                   float P[2][2];       //协方差矩阵
                   float K[2][2];       //增益矩阵
                   float Y[2];           //
                   float PHI_T[2][2];    //
                   float Lambda;         //遗忘因子
				   void (*init)();
                   void (* cal)();
               }RLS_str;
void rls_pmsm_init(RLS_str * v);
void rls_pmsm_cal(RLS_str *);

#define RLS_PMSM_DEFAULTS { \
                           {0,0},\
                           {0,0,0,0},\
                           {0,0,0,0},\
                           {0,0},\
                           {0,0,0,0},\
                            0,\
							(void (*)())  rls_pmsm_init,\
                            (void (*)()) rls_pmsm_cal,\
                           }



#endif /* USER_INC_RLS_PMSM_H_ */
