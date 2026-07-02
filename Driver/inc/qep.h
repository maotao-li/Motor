/*
 * qep.h
 *
 *  Created on: 2019年11月23日
 *      Author: SongtaoLi
 */

#ifndef DRIVER_INC_QEP_H_
#define DRIVER_INC_QEP_H_

#include "DSP2833x_Device.h"     // DSP2833x Headerfile Include File
#include "DSP2833x_Examples.h"   // DSP2833x Examples Include File


#ifndef BI_PI
#define BI_PI 6.28318530717959f
#endif

#define UPPS_NUM    0
#define CCPS_NUM    6
#define PERIOD_QEP  100

typedef struct {
                Uint16 LineEncoder;    	// Parameter:
	            int32 MaxPosCount;

	            float theta_elec;     	// Output: Motor Electrical angle
                float theta_mech;     	// Output: Motor Mechanical Angle
                int DirectionQep;      	// Output: Motor rotation direction
                int32 theta_raw;     		// Variable: Raw angle from Timer 2
                int pole_pairs;     	// Parameter: Number of pole pairs
                int cal_angle;     		// Parameter: Raw angular offset between encoder and phase a
                int index_sync_flag; 	// Output: Index sync status (Q0)

                float Scaler_pr;      // Parameter :  Scaler converting 1/N cycles to a speed
                int32 Num_pr;          // Output :  speed in per-unit
                float SpeedRpm_pr;      // Output : speed in r.p.m.

                int32  oldpos;  	    // Input: Electrical angle
                int32 Num_fr;          // Output :  speed in per-unit
                float Scaler_fr;           // Output :  speed in per-unit
                float SpeedRpm_fr;     	// Output : Speed in rpm  (Q0) - independently with global Q

                float SpeedRpm;        //
                Uint16 CalPrescaler;   //

                float FilterT;         //一阶滤波时间常数
                Uint16 SpeedCount;

                void (*init)();     	// Pointer to the init function
                void (*calc)();    		// Pointer to the calc function
                }  POSSPEED;

/*-----------------------------------------------------------------------------
Define a POSSPEED_handle
-----------------------------------------------------------------------------*/
typedef POSSPEED *POSSPEED_handle;

/*-----------------------------------------------------------------------------
Default initializer for the POSSPEED Object.
-----------------------------------------------------------------------------*/
#define POSSPEED_DEFAULTS {\
        0x0,0x0,\
        0x0, 0x0,0x0,0x0,0x0,0,0,0x0,\
        0,0,0,\
        0,0,0,\
		0,\
		0,0,0,\
        (void (*)(long))POSSPEED_Init,\
        (void (*)(long))POSSPEED_Calc }

/*-----------------------------------------------------------------------------
Prototypes for the functions in posspeed.c
-----------------------------------------------------------------------------*/
void POSSPEED_Init(POSSPEED_handle);
void POSSPEED_Calc(POSSPEED_handle);


#endif /* DRIVER_INC_QEP_H_ */
