/* =================================================================================
File name:       GATE2PWM.H  (IQ version)                      
Originator:		Train Control and Traction Driver Lab by Hou Liming
=====================================================================================*/
#ifndef __GATE2PWM_H__
#define __GATE2PWM_H__

#include "param.h"
typedef struct { 
								float  Ta;// Output: reference phase-a switching function
								float  Tb;// Output: reference phase-b switching function
								float  Tc;// Output: reference phase-c switching function
								float  DUTY;
								u16 Gates;// Output: gates single
								void  (*calc)();// Pointer to calculation function
							 } GATE2PWM;	            

typedef GATE2PWM *GATE2PWM_handle;
/*-----------------------------------------------------------------------------
Default initalizer for the GATE2PWM object.
-----------------------------------------------------------------------------*/                     
#define GATE2PWM_DEFAULTS {0, \
                           0, \
                           0, \
                           0, \
			                     0, \
              			      (void (*)())gate2pwm_calc }

/*------------------------------------------------------------------------------
Prototypes for the functions in GATE2PWM.C
------------------------------------------------------------------------------*/
void gate2pwm_calc(GATE2PWM_handle);
#endif // __GATE2PWM_H__
													
