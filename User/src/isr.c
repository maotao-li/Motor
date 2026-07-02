/*
 * isr.c
 *
 *  Created on: 2018年4月26日
 *      Author: Administrator
 */
#include "isr.h"
#include "DMA.h"

interrupt void epwm1_isr(void)
{
	// 清除中断标志
	EPwm1Regs.ETCLR.bit.INT = 1;

	// 清除中断响应
	PieCtrlRegs.PIEACK.all = PIEACK_GROUP3;
}







