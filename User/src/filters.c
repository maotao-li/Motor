/*
 * filters.c
 *
 *  Created on: 2020Äê11ÔÂ24ÈÕ
 *      Author: SongtaoLi
 */
#include "filters.h"
/*================function=============================*/
/*=========ä¸?˜¶æ»¤æ³¢å™?============*/
void first_order_lowpass_back_euler_init(first_order_lowpass_back_euler_str * v)
{
	v->a = v->Ts/(v->Ts + 1/v->omega);
	v->b = 1 - v->a;
}
void first_order_lowpass_back_euler_cal(first_order_lowpass_back_euler_str * v)
{
	v->y = v->a*v->u + v->b*v->y_last;
	v->y_last = v->y;
}

//void first_order_highpass_back_euler_init(first_order_highpass_back_euler_str * v)
//{
//	v->a = 1/v->omega/(v->Ts + 1/v->omega);
//}
//void first_order_highpass_back_euler_cal(first_order_highpass_back_euler_str *v)
//{
//	v->y = v->a*(v->u - v->u_last + v->y_last);
//	v->y_last = v->y;
//	v->u_last = v->u;
//}

///*=========äºŒé˜¶æ»¤æ³¢å™?============*/
//void second_order_lowpass_tusrin_init(second_order_lowpass_tusrin_str * v)
//{
//	float c,e,f;
//	float den;
//	e = 2*v->xi*v->omega;
//	c = v->omega*v->omega;
//	f = c;
//	den = 4 + 2*e*v->Ts + f*v->Ts* v->Ts;
//	v->u_k  = c*v->Ts*v->Ts/den;
//	v->u_k1 = 2*c*v->Ts*v->Ts/den;
//    v->y_k1 = (-8 + 2*f*v->Ts*v->Ts)/den;
//	v->y_k2 =  (4 - 2*e*v->Ts + f*v->Ts*v->Ts)/den;
//}
//void second_order_lowpass_tusrin_cal(second_order_lowpass_tusrin_str * v)
//{
//	v->y = v->u_k*(v->u+v->u_llast) + v->u_k1*v->u_last \
//	     - v->y_k1*v->y_last - v->y_k2*v->y_llast;
//    v->u_llast = v->u_last;
//	v->u_last  = v->u;
//	v->y_llast = v->y_last;
//	v->y_last  = v->y;
//}
//void second_order_highpass_tusrin_init(second_order_highpass_tusrin_str * v)
//{
//	float e,f;
//	float den;
//	e = 2*v->xi*v->omega;
//	f = v->omega*v->omega;
//	den = 4 + 2*e*v->Ts + f*v->Ts*v->Ts;
//
//	v->u_k  = 4/den;
//	v->u_k1 = -8/den;
//    v->y_k1 = (-8 + 2*f*v->Ts*v->Ts)/den;
//	v->y_k2 =  (4 - 2*e*v->Ts + f*v->Ts*v->Ts)/den;
//}
//void second_order_highpass_tusrin_cal(second_order_highpass_tusrin_str * v)
//{
//	v->y = v->u_k*(v->u+v->u_llast) + v->u_k1*v->u_last \
//	     - v->y_k1*v->y_last - v->y_k2*v->y_llast;
//    v->u_llast = v->u_last;
//	v->u_last  = v->u;
//	v->y_llast = v->y_last;
//	v->y_last  = v->y;
//}
void second_order_bandpass_tusrin_init(second_order_bandpass_tusrin_str * v)
{
	float b,e,f;
	float den;
	e = 2*v->xi*v->omega;
	f = v->omega*v->omega;
	b = e;
	den = 4 + 2*e*v->Ts + f*v->Ts*v->Ts;

	v->u_k  = 2*b*v->Ts/den;
    v->y_k1 = (-8 + 2*f*v->Ts*v->Ts)/den;
	v->y_k2 =  (4 - 2*e*v->Ts + f*v->Ts*v->Ts)/den;
}
void second_order_bandpass_tusrin_cal(second_order_bandpass_tusrin_str * v)
{
	v->y = v->u_k*(v->u-v->u_llast) \
	     - v->y_k1*v->y_last - v->y_k2*v->y_llast;
    v->u_llast = v->u_last;
	v->u_last  = v->u;
	v->y_llast = v->y_last;
	v->y_last  = v->y;
}
//void second_order_bandstop_tusrin_init(second_order_bandstop_tusrin_str * v)
//{
//	float c,e,f;
//	float den;
//	e = 2*v->xi*v->omega;
//	f = v->omega*v->omega;
//	c = f;
//	den = 4 + 2*e*v->Ts + f*v->Ts*v->Ts;
//
//	v->u_k  = ( 4 + c*v->Ts*v->Ts)/den;
//	v->u_k1 = (-8 + 2*c*v->Ts*v->Ts)/den;
//    v->y_k1 = (-8 + 2*f*v->Ts*v->Ts)/den;
//	v->y_k2 = ( 4 - 2*e*v->Ts + f*v->Ts*v->Ts)/den;
//}
//void second_order_bandstop_tusrin_cal(second_order_bandstop_tusrin_str * v)
//{
//	v->y = v->u_k*(v->u+v->u_llast) + v->u_k1*v->u_last \
//	     - v->y_k1*v->y_last - v->y_k2*v->y_llast;
//    v->u_llast = v->u_last;
//	v->u_last  = v->u;
//	v->y_llast = v->y_last;
//	v->y_last  = v->y;
//}



