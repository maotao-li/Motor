/*
 * apa_pmsm.h
 *
 *  Created on: 2021年2月1日
 *      Author: SongtaoLi
 */

#ifndef USER_INC_APA_PMSM_H_
#define USER_INC_APA_PMSM_H_

#include "matrix.h"
typedef struct {
                   float deta[2];         //被观测值
                   float x[2][2];         //
                   float x_t[2][2];       //
                   float y[2];            //
                   float lambda;         //遗忘因子
                   float mu;             //
				   void (*init)();
                   void (* cal)();
               }apa_str;
void apa_pmsm_init(apa_str * v);
void apa_pmsm_cal(apa_str *);

#define APA_PMSM_DEFAULTS { \
                           {0,0},\
                           {0,0,0,0},\
                           {0,0,0,0},\
                           {0,0},\
                            0,\
                            0,\
							(void (*)())apa_pmsm_init,\
                            (void (*)())apa_pmsm_cal,\
                           }

#endif /* USER_INC_APA_PMSM_H_ */
