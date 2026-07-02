/*
 * cpu_timer.c
 *
 *  Created on: 2018Äê4ÔÂ26ÈÕ
 *      Author: Administrator
 */

#include "cpu_timer.h"


void cpu_timer0_init(CpuTimer_str *Str)
{

	EALLOW;	// This is needed to write to EALLOW protected registers
	PieVectTable.TINT0 = &cpu_timer0_isr;
	EDIS;   // This is needed to disable write to EALLOW protected registers

    InitCpuTimers();   // For this example, only initialize the Cpu Timers

// Configure CPU-Timer 0 to interrupt 100 (in uSeconds) 10kHz: 150MHz CPU Freq,
	ConfigCpuTimer(&CpuTimer0, SYSCLOCK , Str->Period);

// To ensure precise timing, use write-only instructions to write to the entire register. Therefore, if any
// of the configuration bits are changed in ConfigCpuTimer and InitCpuTimers (in DSP2833x_CpuTimers.h), the
// below settings must also be updated.

	CpuTimer0Regs.TCR.all = 0x4000;  // Use write-only instruction to set TSS bit = 0
// Enable CPU int1 which is connected to CPU-Timer 0
    IER |= M_INT1;

// Enable TINT0 in the PIE: Group 1 interrupt 7
    PieCtrlRegs.PIEIER1.bit.INTx7 = 1;
}

void cpu_timer1_init(CpuTimer_str *Str)
{

	EALLOW;	// This is needed to write to EALLOW protected registers
	PieVectTable.XINT13 = &cpu_timer1_isr;
	EDIS;   // This is needed to disable write to EALLOW protected registers

	// CpuTimer2 is reserved for DSP BIOS & other RTOS
	// Do not use this timer if you ever plan on integrating
	// DSP-BIOS or another realtime OS.

	// Initialize address pointers to respective timer registers:
	CpuTimer1.RegsAddr = &CpuTimer1Regs;
	// Initialize timer period to maximum:
	CpuTimer1Regs.PRD.all  = 0xFFFFFFFF;
	// Make sure timers are stopped:
	CpuTimer1Regs.TCR.bit.TSS = 1;
	// Reload all counter register with period value:
	CpuTimer1Regs.TCR.bit.TRB = 1;
	// Reset interrupt counters:
	CpuTimer1.InterruptCount = 0;

// Configure CPU-Timer 0 to interrupt 100 (in uSeconds) 10kHz: 150MHz CPU Freq,
	ConfigCpuTimer(&CpuTimer1, SYSCLOCK , Str->Period);

// To ensure precise timing, use write-only instructions to write to the entire register. Therefore, if any
// of the configuration bits are changed in ConfigCpuTimer and InitCpuTimers (in DSP2833x_CpuTimers.h), the
// below settings must also be updated.

	CpuTimer1Regs.TCR.all = 0x4000;  // Use write-only instruction to set TSS bit = 0
// Enable CPU int1 which is connected to CPU-Timer 0
    IER |= M_INT13;

}

