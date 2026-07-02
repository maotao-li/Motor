/*
 * pre_filter.c
 *
 *  Created on: 2020Äê8ÔÂ12ÈÕ
 *      Author: SongtaoLi
 */
#include "pre_filter.h"

void pre_filter_cal(PreFilter_str *v)
{
	float err;

	//calculeate the err
	err = v->input - v->Basic ;// - v->FourthHar[0] - v->SixthHar[0];
	err = err * v->wp;

	//calculate state varibles
	//basic
	v->Basic = v->Basic + err * v->Ts;
//	//First harmonic
//	v->FirstHar[1] = v->FirstHar[1] + 4*v->FirstHar[0]*v->we *v->we*v->Ts;
//	v->FirstHar[0] = v->FirstHar[0] + (err - v->FirstHar[1])*v->Ts;
//    //Third harmonic
//	v->ThirdHar[1] = v->ThirdHar[1] + 9*v->ThirdHar[0]*v->we *v->we*v->Ts;
//	v->ThirdHar[0] = v->ThirdHar[0] + (err - v->ThirdHar[1])*v->Ts;
//    //Fourth harmonic
//	v->FourthHar[1] = v->FourthHar[1] + 16*v->FourthHar[0]*v->we *v->we*v->Ts;
//	v->FourthHar[0] = v->FourthHar[0] + (err - v->FourthHar[1])*v->Ts;
    //Fourth harmonic
	v->SixthHar[1] = v->SixthHar[1] + 36*v->SixthHar[0]*v->we *v->we*v->Ts;
	v->SixthHar[0] = v->SixthHar[0] + (err - v->SixthHar[1])*v->Ts;


	v->output = v->Basic;
}

///**
// * @biref:lowpass filter function
// * @paramter:
// * */
//void lowpass_filter_cal(LowPassFlitter_str * v)
//{
//	v->output = v->input*v->T + v->output*(1.0f - v->T);
//}




