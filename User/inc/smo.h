/*
 * smo.h
 *
 *  Created on: 2020年8月12日
 *      Author: SongtaoLi
 */

#ifndef USER_INC_SMO_H_
#define USER_INC_SMO_H_

typedef struct {
	             //input
	             float u_alpha;
	             float u_beta;
	             float i_alpha;
	             float i_beta;
	             float we;
	             //constant parameter
	             float Ld;
	             float Lq;
	             float Rs;
	             float Ts;
	             //outout & state varibles
	             float e_alpha;
	             float e_beta;
	             //state varibles
	             float ie_alpha;
	             float ie_beta;
	             //calback function pointer
	             void (*cal)();
               }SMO_str;
/**
  * @brief: 基于扩展反电动势一阶滑模观测器
  * @note:
  * */
void smo_cal(SMO_str * v);

#define SMO_DEFAULTS {\
                      0,0,0,0,0,\
					  0,0,0,0,\
					  0,0,\
					  0,0,\
					  (void (*)())smo_cal,\
                     }


#endif /* USER_INC_SMO_H_ */
