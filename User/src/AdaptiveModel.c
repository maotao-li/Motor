///*
// * AdaptiveModel.c
// *
// *  Created on: 2021Äê1ÔÂ21ÈÕ
// *      Author: SongtaoLi
// */
//#include "AdaptiveModel.h"
//
//void Activeupdate2(Adaptive_Model* F)
//{
//    // Limit the position within 0 to 2PI
//    F->position = F->position - floor(F->position / (2 * PI))*(2 * PI);
//
//   // gamasigma current find
//    float valpha, ialpha, data, mag, PLL_Input;
//    float CosE, SinE, ActiveF, Rs_Error, Active_Flux_Error;
//
//    valpha = F->vgama;
//    ialpha = F->igama;
//
//    // trasform the current and voltage to gamasigma frame
//    F->vgama  =  valpha*cos(F->position)     +  F->vsigma*sin(F->position);
//    F->vsigma = -valpha*sin(F->position)     +  F->vsigma*cos(F->position);
//
//    F->igama  =  F->igama *cos(F->position)  +  F->isigma*sin(F->position);
//    F->isigma = -ialpha*sin(F->position)     +  F->isigma*cos(F->position);
//
//    // output the active flux
//    F->GamaFlux  =  F->GamaState  - (F->Lq)*( F->igama) ;  // gamma flux
//	F->SigmaFlux =  F->SigmaState - (F->Lq)*( F->isigma);  // sigma flux
//
//     // Calculate the  error using the true d-axis current
//
//    mag           = sqrt(F->GamaFlux*F->GamaFlux +F->SigmaFlux*F->SigmaFlux);
//    CosE          = F->GamaFlux/mag;
//    SinE          = F->SigmaFlux/mag;
//     //Active Flux Error
//    F->Aflux_mag = F->pm_flux_integral + (F->Ld-F->Lq)*(F->igama*CosE + F->isigma*SinE) + F->pm_flux;
//    Active_Flux_Error = mag - F->Aflux_mag;
//    // we have two options for current model, adaptive or conventional approach
//    data          =(F->Ld -F->Lq)*(F->igama*CosE +F->isigma*SinE); // (Ld-Lq)* idreal, the two approaches
//    ActiveF       =F->Aflux_mag;//data + F->pm_flux;  //  data + flux
//    F->ErroRsigma = ActiveF*SinE - F->SigmaFlux;
//    F->ErrorGama  = ActiveF*CosE - F->GamaFlux;
//
//    // PLL input
//    PLL_Input = atan2(F->SigmaFlux, F->GamaFlux); // atan2(F->SigmaFluxLPF,F->GamaFluxLPF);
//    F->speed = F->kpPLL * PLL_Input + F->pll_Integral;
//    // ACtive Flux Gains
//    F->Gain1 = 2.5+0.5*abs(F->speed);
////    F->Gain1 =0.5*abs(F->speed)+50;
//    F->Gain2 = 0.5*F->speed;
//    // Rs Observer input
//    Rs_Error = F->ErrorGama * F->igama + F->ErroRsigma * F->isigma;
//    //F->Rs = F->kpRs*Rs_Error +F->Rs_Integral; // can be enabled or disbaled depending on the operation range
//
//
//
//    // Update
//	F->GamaState    = F->GamaState    + F->SampleTime*(F->vgama -  (F->Rs)*F->igama + (F->Lq)*F->isigma*F->speed + F->speed*F->SigmaFlux + F->Gain1* ((F->ErrorGama))- F->Gain2* ((F->ErroRsigma)));
//	F->SigmaState   = F->SigmaState   + F->SampleTime*(F->vsigma - (F->Rs)*F->isigma -(F->Lq)*F->igama*F->speed - F->speed*F->GamaFlux + F->Gain1* ((F->ErroRsigma)) + F->Gain2* ((F->ErrorGama)));
//
//    // PLL Update
//    F->pll_Integral = F->pll_Integral + F->SampleTime * F->kiPLL * PLL_Input;
//    F->position     = F->position + F->SampleTime * F->speed;
//    F->pll_speed    = F->pll_speed + F->SampleTime * F->pll_wc * (F->speed - F->pll_speed);
//
//    // Update the Resistance
//   // F->Rs_Integral          = F->Rs_Integral + F->kiRs * F->SampleTime * Rs_Error;
//    F->pm_flux_integral     = F->pm_flux_integral + F->SampleTime*F->kPmflux*(mag -F->Aflux_mag );
//    F->GamaFluxLPF     =   F->GamaFluxLPF  + F->wc*F->SampleTime*(F->GamaFlux - F->GamaFluxLPF);
//    F->SigmaFluxLPF    =   F->SigmaFluxLPF + F->wc*F->SampleTime*(F->SigmaFlux - F->SigmaFluxLPF);
//
//}
//
//
//
