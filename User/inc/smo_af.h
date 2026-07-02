/*
 * smo.af.h
 *
 *  Created on: 2020年12月8日
 *      Author: SongtaoLi
 */

#ifndef USER_INC_SMO_AF_H_
#define USER_INC_SMO_AF_H_

typedef struct {
	             //input
	             float u_alpha;
	             float u_beta;
	             float i_alpha;
	             float i_beta;
	             //constant parameter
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
               }SMO_AF_str;
/**
  * @brief: 基于有效磁链的反电动势一阶滑模观测器
  * @note:
  * */
void smo_af_cal(SMO_AF_str * v);

#define SMO_AF_DEFAULTS {\
                          0,0,0,0,\
                          0,0,0,\
                          0,0,\
                          0,0,\
                          (void (*)())smo_af_cal,\
                         }
#endif /* USER_INC_SMO_AF_H_ */
