/* =================================================================================
File name:       VOLT_CALC.C   (IQ version)                   
Originator:		Train Control and Traction Driver Lab by Hou Liming
//详见电压重构原理，本C程序为电压重构+3/2变换
=====================================================================================*/

#include "volt_calc.h"

void phase_voltage_calc(PHASEVOLTAGE *v)
{	
    // float temp;
    // // calculate the 3 Phase voltages
    // v->Vdc_THIRD = (ONE_THIRD*v->Vdc_Meas);
    // // Phase A
  	// temp = v->MfuncV1 + v->MfuncV1 - v->MfuncV2 - v->MfuncV3;
    // v->VphaseA = (v->Vdc_THIRD*temp);
    // // Phase B
	  // temp = v->MfuncV2 + v->MfuncV2 - v->MfuncV1 - v->MfuncV3;
    // v->VphaseB = (v->Vdc_THIRD*temp);
    // // Phase C
	  // temp = v->MfuncV3 + v->MfuncV3 - v->MfuncV1 - v->MfuncV2;
    // v->VphaseC = (v->Vdc_THIRD*temp);

    // //电压3/2变换
    // // Voltage transformation (a,b,c)  ->  (Alpha,Beta)
    // // Alpha-axis
    // v->Valpha = v->VphaseA;
     
    // // Beta-axis
    // v->Vbeta = ( (v->VphaseA + 2*v->VphaseB) * INV_SQRT3);
	
	
	float temp;
    // calculate the 3 Phase voltages
    v->Vdc_THIRD = (ONE_THIRD*v->Vdc_Meas);
    // Phase A
  	temp = v->MfuncV1 + v->MfuncV1 - v->MfuncV2 - v->MfuncV3;
    v->VphaseA = (v->Vdc_THIRD*temp);
    // Phase B
	  temp = v->MfuncV2 + v->MfuncV2 - v->MfuncV1 - v->MfuncV3;
    v->VphaseB = (v->Vdc_THIRD*temp);
    // Phase C
	  temp = v->MfuncV3 + v->MfuncV3 - v->MfuncV1 - v->MfuncV2;
    v->VphaseC = (v->Vdc_THIRD*temp);

    //电压3/2变换
    // Voltage transformation (a,b,c)  ->  (Alpha,Beta)
    // Alpha-axis
    v->Valpha = v->VphaseA;
     
    // Beta-axis
    v->Vbeta = ( (v->VphaseA + 2*v->VphaseB) * INV_SQRT3);

}
//===========================================================================
// No more.
//===========================================================================




