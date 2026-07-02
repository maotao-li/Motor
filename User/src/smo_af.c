/*
 * smo_af.c
 *
 *  Created on: 2020年12月8日
 *      Author: SongtaoLi
 */
#include "smo_af.h"
/**
  * @brief: 基于有效磁链的反电动势一阶滑模观测器
  * @note:
  * */
void smo_af_cal(SMO_AF_str * v)
{
	float ialpha_d,ibeta_d;
	float ialpha_err,ibeta_err;

	//计算观测电流微分
	ialpha_d = v->u_alpha - v->e_alpha - v->Rs*v->ie_alpha;
	ibeta_d  = v->u_beta  - v->e_beta  - v->Rs*v->ie_beta;

	//计算观测电流
	v->ie_alpha = v->ie_alpha + ialpha_d*v->Ts/v->Lq;
	v->ie_beta  = v->ie_beta  + ibeta_d *v->Ts/v->Lq;

	//滑模函数计算
	ialpha_err = v->ie_alpha - v->i_alpha;
	ibeta_err  = v->ie_beta  - v->i_beta;

	if(ialpha_err>0)
		v->e_alpha = 300;
	else if(ialpha_err<0)
		v->e_alpha = -300;
	else
		v->e_alpha = 0;

	if(ibeta_err>0)
		v->e_beta = 300;
	else if(ibeta_err<0)
		v->e_beta = -300;
	else
		v->e_beta = 0;
}





