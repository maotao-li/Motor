/*
 * sogi.c
 *
 *  Created on: 2020Äê11ÔÂ24ÈÕ
 *      Author: SongtaoLi
 */
#include "sogi.h"

void sogi_cal(sogi_str * v)
{
	float temp;
	temp = (v->signal - v->intg1)*v->gain - (v->intg2*v->omega);
	v->intg1 = v->intg1 + v->Ts*v->omega*temp;
	v->intg2 = v->intg2 + v->Ts*v->intg1;
	v->alpha = v->intg1;
	v->beta  = v->intg2*v->omega;
}



