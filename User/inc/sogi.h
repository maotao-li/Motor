/*
 * sogi.h
 *
 *  Created on: 2020Äê11ÔÂ24ÈÕ
 *      Author: SongtaoLi
 */

#ifndef USER_INC_SOGI_H_
#define USER_INC_SOGI_H_


typedef struct {
                 //input
                 float omega;
                 float signal;
                 //output
                 float alpha;
                 float beta;
                 //parameter
                 float gain;
                 float Ts;
                 //state varibles
                 float intg1;
                 float intg2;
                 void(*cal)();
               }sogi_str;

 void sogi_cal(sogi_str *v);

 #define SOGI_DEFAULTS {\
                        0,0,\
                        0,0,\
                        0,0,\
                        0,0,\
                        (void(*)())sogi_cal,\
                       }


#endif /* USER_INC_SOGI_H_ */
