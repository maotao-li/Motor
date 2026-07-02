/*
 * cpx_crt_reg.c
 *
 *  Created on: 2020年7月13日
 *      Author: SongtaoLi
 */
#include "cpx_crt_reg.h"
//算法4
void cur_reg_init_4(cur_reg_str * Str)
{
    Str->iExpKp = expf(-Str->R/(0.5*(Str->Lq+Str->Ld))*Str->Ts);
}

void cur_reg_cal_4(cur_reg_str * Str)
{
    double DelayTheta;
    double Sine,Cosine;

    DelayTheta = Str->Ts*Str->We;
    Sine = sinf(DelayTheta);
    Cosine = cosf(DelayTheta);

    Str->idError = Str->idRef - Str->idFdb;
    Str->iqError = Str->iqRef - Str->iqFdb;

    Str->id_pout = Str->Kd*Str->idError;
    Str->iq_pout = Str->Kd*Str->iqError;

    Str->idExp = Str->id_pout*Cosine - Str->iq_pout*Sine;
    Str->iqExp = Str->iq_pout*Cosine + Str->id_pout*Sine;

    Str->idExpP = Str->id_pout * Str->iExpKp;
    Str->iqExpP = Str->iq_pout * Str->iExpKp;

    Str->id_iout = Str->id_iout + (Str->idExp - Str->idExpP);
    Str->iq_iout = Str->iq_iout + (Str->iqExp - Str->iqExpP);

    Str->id_sum = Str->id_iout + Str->idExpP;
    Str->iq_sum = Str->iq_iout + Str->iqExpP;

    Str->Outd = Str->id_sum*Cosine - Str->iq_sum*Sine;
    Str->Outq = Str->iq_sum*Cosine + Str->id_sum*Sine;
}




