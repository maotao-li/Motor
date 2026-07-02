/*
 * cpu_timer.h
 *
 *  Created on: 2018Äê4ÔÂ24ÈÕ
 *      Author: Administrator
 */

#ifndef USER_INC_CPU_TIMER_H_
#define USER_INC_CPU_TIMER_H_

#include "DSP2833x_Device.h"     // DSP2833x Headerfile Include File
#include "DSP2833x_Examples.h"   // DSP2833x Examples Include File
#include "isr.h"


typedef struct
{
    Uint16 Period;   // uint us
    void (*init)();
}CpuTimer_str;
void cpu_timer0_init(CpuTimer_str *Str);
void cpu_timer1_init(CpuTimer_str *Str);
#define CPU_TIMER_DEFAULTS {\
                            0,\
                            (void (*)()) cpu_timer0_init\
                           }



#endif /* USER_INC_CPU_TIMER_H_ */
