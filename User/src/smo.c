/*
 * smo.c
 *
 *  Created on: 2020年8月12日
 *      Author: SongtaoLi
 */
#include "smo.h"

/**
  * @brief: 基于扩展反电动势一阶滑模观测器
  * @note:
  * */
void smo_cal(SMO_str * v)
{
	float temp1,ialpha_d,ibeta_d;
	float ialpha_err,ibeta_err;

	//计算观测电流微分
	temp1 = (v->Ld - v->Lq)*v->we;
	ialpha_d = v->u_alpha - v->e_alpha - temp1*v->i_beta  - v->Rs*v->ie_alpha;
	ibeta_d  = v->u_beta  - v->e_beta  + temp1*v->i_alpha - v->Rs*v->ie_beta;

	//计算观测电流
	v->ie_alpha = v->ie_alpha + ialpha_d*v->Ts/v->Ld;
	v->ie_beta  = v->ie_beta  + ibeta_d *v->Ts/v->Ld;

	//滑模函数计算
	ialpha_err = v->ie_alpha - v->i_alpha;
	ibeta_err  = v->ie_beta  - v->i_beta;

	if(ialpha_err>0)
		v->e_alpha = 200;
	else if(ialpha_err<0)
		v->e_alpha = -200;
	else
		v->e_alpha = 0;

	if(ibeta_err>0)
		v->e_beta = 200;
	else if(ibeta_err<0)
		v->e_beta = -200;
	else
		v->e_beta = 0;

}




