#ifndef __SVPWM_H__
#define __SVPWM_H__

#include "DSP2833x_Device.h"     // DSP2833x Headerfile Include File
#include "DSP2833x_Examples.h"   // DSP2833x Examples Include File
#include "math.h"
#include "float.h"
#include "isr.h"

//------ User Area----------//


#define DEAD_ENABLE



typedef struct {
    Uint32 MyPeriod;     // unit (us)
    Uint16 MyEpwmPeriod;

    Uint16 MyPrescale;    // Input: Period scaler
    Uint16 MyHspClk;

    float  MyDeadTime;    // unit (us);
    Uint16 MyEpwmDeadTime;

    float MfuncC1;        // Input: EPWM1 A&B Duty cycle ratio
    float MfuncC2;        // Input: EPWM2 A&B Duty cycle ratio
    float MfuncC3;        // Input: EPWM3 A&B Duty cycle ratio
    void (*init)();       // Pointer to the init function
    void (*update)();     // Pointer to the update function
} PWMGEN_str ;


void three_pwm_init(PWMGEN_str * Str);
void pwm_update(PWMGEN_str *Str);

#define THREE_PWM_DEFAULTS { \
                             0,0,\
                             0,0,\
							 0,0,\
							 0,0,0,\
							 (void (*)()) three_pwm_init,\
							 (void (*)()) pwm_update\
                           }

#endif



