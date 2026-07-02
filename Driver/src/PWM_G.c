//***************************************************/
//文件名：SVPWM.c
//功能：调用28335内部PWM模块生成SVPWM输出测试文件
//说明：输入信息采用结构体，使用时改变结构体指针即可改变输入信号。
//     InitSvpwm（）函数提供PWM模块初始化以及相应PIE中断的配置。
//     通过park逆变换得到静止平面坐标系下的电压信号。
//     在PWM定时器下溢中断中更新比较器的值，即每个PWM周期更新一次
//****************************************************/

#include "PWM_G.h"


void InitEPwm1(Uint16 Period,Uint16 DeadTime,Uint16 Prescale,Uint16 HspClk)
{

	InitEPwm1Gpio();

    // 配置时钟

	EPwm1Regs.TBPHS.half.TBPHS = 0x0000;           // 相位初值
	EPwm1Regs.TBCTR = 0x0000;                      // 计数初值
	EPwm1Regs.TBPRD = Period;                         // 设置周期

	EPwm1Regs.TBCTL.bit.CTRMODE = TB_COUNT_UPDOWN;             // 增减计数模式
	EPwm1Regs.TBCTL.bit.PHSEN = TB_DISABLE;               // 禁用相位加载同步
	EPwm1Regs.TBCTL.bit.HSPCLKDIV = HspClk;           // TBCLK = SYSCLKOUT / (HSPCLKDIV × CLKDIV)
	EPwm1Regs.TBCTL.bit.CLKDIV = Prescale	;
    EPwm1Regs.TBCTL.bit.SYNCOSEL = TB_CTR_ZERO;

	// 配置比较寄存器
//	EPwm1Regs.CMPCTL.bit.SHDWAMODE = CC_SHADOW;          //使用阴影寄存器
//	EPwm1Regs.CMPCTL.bit.SHDWBMODE = CC_SHADOW;
//	EPwm1Regs.CMPCTL.bit.LOADAMODE = CC_CTR_ZERO;          //计数器值为0时更新比较器值
//	EPwm1Regs.CMPCTL.bit.LOADBMODE = CC_CTR_ZERO;

	// 设置比较器初值
	EPwm1Regs.CMPA.half.CMPA = Period/2;

	// 模式设定
	EPwm1Regs.AQCTLA.bit.CAU = AQ_SET;             // Set PWM1A on Zero
	EPwm1Regs.AQCTLA.bit.CAD = AQ_CLEAR;


    EPwm1Regs.DBCTL.bit.OUT_MODE = DB_FULL_ENABLE;
	EPwm1Regs.DBCTL.bit.POLSEL = DB_POLSEL_AHC;
	EPwm1Regs.DBCTL.bit.IN_MODE = DBA_ALL;
	EPwm1Regs.DBRED = DeadTime;
	EPwm1Regs.DBFED = DeadTime;

    // 配置中断
    EPwm1Regs.ETSEL.bit.INTSEL = ET_CTR_ZERO;             // 计数值到0触发事件
    EPwm1Regs.ETSEL.bit.INTEN = INT_DISABLE;                // 使能中断
    EPwm1Regs.ETPS.bit.INTPRD = ET_1ST;              // 每次事件发生都触发中断
}


void InitEPwm2(Uint16 Period,Uint16 DeadTime,Uint16 Prescale,Uint16 HspClk)
{

    InitEPwm2Gpio();

    EPwm2Regs.TBPHS.half.TBPHS = 0x0000;
    EPwm2Regs.TBPRD = Period;
    EPwm2Regs.TBCTR = 0x0000;

    EPwm2Regs.TBCTL.bit.CTRMODE = TB_COUNT_UPDOWN;
    EPwm2Regs.TBCTL.bit.PHSEN = TB_DISABLE;
    EPwm2Regs.TBCTL.bit.HSPCLKDIV = HspClk;
    EPwm2Regs.TBCTL.bit.CLKDIV = Prescale;
    EPwm2Regs.TBCTL.bit.SYNCOSEL = TB_CTR_ZERO;

//    EPwm2Regs.CMPCTL.bit.SHDWAMODE = CC_SHADOW;
//    EPwm2Regs.CMPCTL.bit.SHDWBMODE = CC_SHADOW;
//    EPwm2Regs.CMPCTL.bit.LOADAMODE = CC_CTR_ZERO;
//    EPwm2Regs.CMPCTL.bit.LOADBMODE = CC_CTR_ZERO;

    EPwm2Regs.CMPA.half.CMPA = Period/2;

    EPwm2Regs.AQCTLA.bit.CAU = AQ_SET;             // Set PWM1A on Zero
    EPwm2Regs.AQCTLA.bit.CAD = AQ_CLEAR;

    //config dead band
    EPwm2Regs.DBCTL.bit.OUT_MODE = DB_FULL_ENABLE;
	EPwm2Regs.DBCTL.bit.POLSEL = DB_POLSEL_AHC;
	EPwm2Regs.DBCTL.bit.IN_MODE = DBA_ALL;
	EPwm2Regs.DBRED = DeadTime;
	EPwm2Regs.DBFED = DeadTime;

    EPwm2Regs.ETSEL.bit.INTEN = INT_DISABLE;                 //屏蔽中断

}

void InitEPwm3(Uint16 Period,Uint16 DeadTime,Uint16 Prescale,Uint16 HspClk)
{

	InitEPwm3Gpio();

    EPwm3Regs.TBPRD = Period;
    EPwm3Regs.TBPHS.half.TBPHS = 0x0000;
    EPwm3Regs.TBCTR = 0x0000;

    EPwm3Regs.TBCTL.bit.CTRMODE = TB_COUNT_UPDOWN;
    EPwm3Regs.TBCTL.bit.PHSEN = TB_DISABLE;
    EPwm3Regs.TBCTL.bit.HSPCLKDIV = HspClk;
    EPwm3Regs.TBCTL.bit.CLKDIV = Prescale;
    EPwm3Regs.TBCTL.bit.SYNCOSEL = TB_CTR_ZERO;

//    EPwm3Regs.CMPCTL.bit.SHDWAMODE = CC_SHADOW;
//    EPwm3Regs.CMPCTL.bit.SHDWBMODE = CC_SHADOW;
//    EPwm3Regs.CMPCTL.bit.LOADAMODE = CC_CTR_ZERO;
//    EPwm3Regs.CMPCTL.bit.LOADBMODE = CC_CTR_ZERO;

    EPwm3Regs.CMPA.half.CMPA = Period/2;

    EPwm3Regs.AQCTLA.bit.CAU = AQ_SET;             // Set PWM1A on Zero
    EPwm3Regs.AQCTLA.bit.CAD = AQ_CLEAR;

    //config dead band
    EPwm3Regs.DBCTL.bit.OUT_MODE = DB_FULL_ENABLE;
	EPwm3Regs.DBCTL.bit.POLSEL = DB_POLSEL_AHC;
	EPwm3Regs.DBCTL.bit.IN_MODE = DBA_ALL;
	EPwm3Regs.DBRED = DeadTime;
	EPwm3Regs.DBFED = DeadTime;

    EPwm3Regs.ETSEL.bit.INTEN =INT_DISABLE;
}

void three_pwm_init(PWMGEN_str * Str)
{

	Uint16 tempHSPCLKDIV=1,tempCLKDIV=1;   // must be set "1"
    Uint32 tempValue = 0;
	if(Str->MyHspClk>0)
		tempHSPCLKDIV = Str->MyHspClk * 2;
	if(Str->MyPrescale>0)
		tempCLKDIV = tempCLKDIV<< Str->MyPrescale;
	// Attention !!   EpwmPeriod = Period*SYSCLOCK / tempHSPCLKDIV / tempHSPCLKDIV / 2
	// but when Period more than 400 ,the result would overflow (16bit),so adopt following way
	tempValue = Str->MyPeriod*SYSCLOCK;
	Str->MyEpwmPeriod = tempValue / tempHSPCLKDIV / tempHSPCLKDIV / 2;
	Str->MyEpwmDeadTime = Str->MyDeadTime*2*Str->MyEpwmPeriod/Str->MyPeriod;

    EALLOW;
    PieVectTable.EPWM1_INT = &epwm1_isr;
    EDIS;

    EALLOW;
    SysCtrlRegs.PCLKCR0.bit.TBCLKSYNC = 0;
    EDIS;

    InitEPwm1(Str->MyEpwmPeriod,Str->MyEpwmDeadTime,Str->MyPrescale,Str->MyHspClk);
    InitEPwm2(Str->MyEpwmPeriod,Str->MyEpwmDeadTime,Str->MyPrescale,Str->MyHspClk);
    InitEPwm3(Str->MyEpwmPeriod,Str->MyEpwmDeadTime,Str->MyPrescale,Str->MyHspClk);

    EPwm1Regs.CMPA.half.CMPA = Str->MyEpwmPeriod;
    EPwm2Regs.CMPA.half.CMPA = Str->MyEpwmPeriod;
    EPwm3Regs.CMPA.half.CMPA = Str->MyEpwmPeriod;

    EALLOW;
    SysCtrlRegs.PCLKCR0.bit.TBCLKSYNC = 1;
    EDIS;

    // enable CPU INT3
    IER |= M_INT3;

    // 使能中断 EPWM INT1 位于PIE中断分组3.1
    PieCtrlRegs.PIEIER3.bit.INTx1 = 1;
}

void pwm_update(PWMGEN_str *Str)
{

//        EPwm1Regs.TBPRD = Str->MyPeriod;
//        EPwm2Regs.TBPRD = Str->MyPeriod;
//        EPwm3Regs.TBPRD = Str->MyPeriod;
// Compute the compare 1  from the PWM 1A&1B duty cycle ratio
		EPwm1Regs.CMPA.half.CMPA = (int16)(Str->MyEpwmPeriod * (2 * Str->MfuncC1));

// Compute the compare 2  from the PWM 2A&2B duty cycle ratio
		EPwm2Regs.CMPA.half.CMPA = (int16)(Str->MyEpwmPeriod * (2 * Str->MfuncC2));

// Compute the compare 3  from the PWM 3A&3B duty cycle ratio
		EPwm3Regs.CMPA.half.CMPA = (int16)(Str->MyEpwmPeriod * (2 * Str->MfuncC3));

//// Compute the compare 1  from the PWM 1A&1B duty cycle ratio
//        EPwm1Regs.CMPA.half.CMPA = (int16)(Str->MyEpwmPeriod * (1 -2 * Str->MfuncC1));
//
//// Compute the compare 2  from the PWM 2A&2B duty cycle ratio
//        EPwm2Regs.CMPA.half.CMPA = (int16)(Str->MyEpwmPeriod * (1 -2 * Str->MfuncC2));
//
//// Compute the compare 3  from the PWM 3A&3B duty cycle ratio
//        EPwm3Regs.CMPA.half.CMPA = (int16)(Str->MyEpwmPeriod * (1 -2 * Str->MfuncC3));

}





