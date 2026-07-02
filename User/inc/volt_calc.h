/* =================================================================================
File name:       VOLT_CALC.H  (IQ version)                   
Originator:		Train Control and Traction Driver Lab by Hou Liming&Cui Hengbin
=====================================================================================*/
#ifndef __VOLT_CAL_H__
#define __VOLT_CAL_H__

#include "param.h"
typedef struct 	{ float  Vdc_Meas;
                  float  Vdc_THIRD;		// Input: DC-bus voltage/3 (pu)
                  float  MfuncV1;  		// Input: Modulation voltage phase A (pu)
                  float  MfuncV2;			// Input: Modulation voltage phase B (pu)
                  float  MfuncV3;			// Input: Modulation voltage phase C (pu)
         //               Uint32  OutOfPhase; 	// Parameter: Out of Phase adjustment (0 or 1) (Q0) - independently with global Q
                  float  VphaseA;			// Output: Phase voltage phase A (pu)
                  float  VphaseB;			// Output: Phase voltage phase B (pu)
                  float  VphaseC;			// Output: Phase voltage phase C (pu)
                  float  Valpha;			// Output: Stationary d-axis phase voltage (pu)
                  float  Vbeta;  			// Output: Stationary q-axis phase voltage (pu)
		  	  	      void  (*calc)();		// Pointer to calculation function 
				        } PHASEVOLTAGE;	                   

typedef PHASEVOLTAGE *PHASEVOLTAGE_handle; 

/*
OutOfPhase = 1 for the out of phase correction if
* MfuncV1 is out of phase with PWM1,
* MfuncV2 is out of phase with PWM3,
* MfuncV3 is out of phase with PWM5,
otherwise, set 0 if their phases are correct.
*/

/*-----------------------------------------------------------------------------
Default initalizer for the PHASEVOLTAGE object.
-----------------------------------------------------------------------------*/                     
#define PHASEVOLTAGE_DEFAULTS { 0,0, \
								0, \
								0, \
								0, \
								0, \
								0, \
								0, \
								0, \
							    0, \
                               (void (*)())phase_voltage_calc }

/*------------------------------------------------------------------------------
Prototypes for the functions in VOLT_CAL.C
------------------------------------------------------------------------------*/
void phase_voltage_calc(PHASEVOLTAGE_handle);

#endif // __VOLT_CAL_H__
