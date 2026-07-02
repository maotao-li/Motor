/*
 * isr.h
 *
 *  Created on: 2018Äê4ÔÂ26ÈÕ
 *      Author: Administrator
 */

#ifndef USER_INC_ISR_H_
#define USER_INC_ISR_H_

#include "DSP2833x_Device.h"     // DSP2833x Headerfile Include File
#include "DSP2833x_Examples.h"   // DSP2833x Examples Include File

//extern InfoGet_str InfoGetModel;

interrupt void epwm1_isr(void);
interrupt void cpu_timer0_isr(void);
interrupt void cpu_timer1_isr(void);

#endif /* USER_INC_ISR_H_ */
