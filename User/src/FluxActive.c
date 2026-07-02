/*
 * FluxActive.c
 *
 *  Created on: 2020Äê12ÔÂ17ÈÕ
 *      Author: SongtaoLi
 */
#include "FluxActive.h"
#include <math.h>
void Activeupdate(Flux* F)
{
   // gamasigma current Calculate
    float valpha, ialpha, data, mag;
    float CosE, SinE, ActiveF;

    float ThetaSine,ThetaConsine;

    valpha = F->vgama;
    ialpha = F->igama;

    ThetaSine = sinf(F->position);
    ThetaConsine = cosf(F->position);
    // trasform the current and voltage to gamasigma frame
    F->vgama  =  valpha*ThetaConsine     +  F->vsigma*ThetaSine;
    F->vsigma = -valpha*ThetaSine     +  F->vsigma*ThetaConsine;

    F->igama  =  F->igama *ThetaConsine +  F->isigma*ThetaSine;
    F->isigma = -ialpha*ThetaSine    +  F->isigma*ThetaConsine;

    // output the active flux
    F->GamaFlux  =  F->GamaState  - (F->Lq)*( F->igama) ;  // gamma flux
	F->SigmaFlux =  F->SigmaState - (F->Lq)*( F->isigma);  // sigma flux

     // Calculate the  error using the true d-axis current

    mag           = sqrtf(F->GamaFlux*F->GamaFlux +F->SigmaFlux*F->SigmaFlux);
    CosE          = F->GamaFlux/mag;
    SinE          = F->SigmaFlux/mag;
    data          =(F->Ld -F->Lq)*(F->igama*CosE + F->isigma*SinE); // (Ld-Lq)*id
    ActiveF       = data + F->pm_flux;   // ussing the proposed approach = (F->Ld -F->Lq)*F->igama + flux; //with a psuedo d-axis current
    // Estimation Error
    F->ErrorGama  = ActiveF*CosE - F->GamaFlux;
    F->ErrorSigma = ActiveF*SinE - F->SigmaFlux;
    // Update

	F->GamaState   = F->GamaState    + F->SampleTime*(F->vgama -  (F->Rs)*F->igama + (F->Lq)*F->isigma*F->speed + F->speed*F->SigmaFlux + F->Gain1* ((F->ErrorGama))  - F->Gain2* ((F->ErrorSigma)));
	F->SigmaState  = F->SigmaState   + F->SampleTime*(F->vsigma - (F->Rs)*F->isigma -(F->Lq)*F->igama*F->speed - F->speed*F->GamaFlux   + F->Gain1* ((F->ErrorSigma)) + F->Gain2* ((F->ErrorGama)));
   // F->pm_flux     = F->pm_flux      + F->SampleTime*5*(mag - data - F->pm_flux);
}



