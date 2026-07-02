/*
 * analog_sample.c
 *
 *  Created on: 2020年6月24日
 *      Author: SongtaoLi
 */
#include "analog_sample.h"
volatile Uint16 ADCConvertedValue[REPEAT_NUM][num_e]; //adc采样数据在内存中的存储位置。注意：该数据三种方式都在用，只是跳入数据的方式不同
volatile Uint16 ADCCountNum = 0;  //中断方式下记录的最新数据所在位置

#define USER_PWM_PRESCALE   TB_CLKDIV2
#define USER_PWM_HSPCLK     TB_HSPCLKDIV2

//固定模式下的adc配置
#define ADCTRL1_INIT_STATE  0x0114    //ADC_SUS_MODE0 + ADC_ACQ_PS_2 + ADC_CPS_1 + ADC_SEQ_CASC
#define ADCTRL2_INIT_STATE  0x0000


///**
// *@ brief:出发adc采样的pwm配置函数
// * */
//void adc_pwm_init(Uint16 Period,Uint16 Prescale,Uint16 HspClk)
//{
//
//	Uint16 tempHSPCLKDIV=1,tempCLKDIV=1;   // must be set "1"
//	Uint16 EpwmPeriod;
//	Uint32 tempValue = 0;
//
//	if(HspClk>0)
//		tempHSPCLKDIV = HspClk * 2;
//	if(Prescale>0)
//		tempCLKDIV = tempCLKDIV<< Prescale;
//
//	tempValue = Period;
//	tempValue = tempValue * SYSCLOCK ;
//	EpwmPeriod = tempValue / tempHSPCLKDIV / tempHSPCLKDIV /2 ;
//
//
//    EPwm4Regs.TBCTL.bit.CTRMODE = TB_COUNT_UPDOWN;        // 增减计数模式
//	EPwm4Regs.TBPRD = EpwmPeriod;                         // 设置周期
//	EPwm4Regs.TBCTL.bit.PHSEN = TB_DISABLE;               // 禁用相位加载同步
//	EPwm4Regs.TBPHS.half.TBPHS = 0x0000;           // 相位初值
//	EPwm4Regs.TBCTR = 0x0000;                      // 计数初值
//	EPwm4Regs.TBCTL.bit.HSPCLKDIV = HspClk;           // TBCLK = SYSCLKOUT / (HSPCLKDIV × CLKDIV)
//	EPwm4Regs.TBCTL.bit.CLKDIV = Prescale;
//
//
//	// 配置比较寄存器
//	EPwm4Regs.CMPCTL.bit.SHDWAMODE = CC_SHADOW;          //使用阴影寄存器
//	EPwm4Regs.CMPCTL.bit.SHDWBMODE = CC_SHADOW;
//    EPwm4Regs.CMPCTL.bit.LOADAMODE = CC_CTR_ZERO;          //计数器值为0时更新比较器值
//	EPwm4Regs.CMPCTL.bit.LOADBMODE = CC_CTR_ZERO;
//
//	 // 设置比较器初值
//	EPwm4Regs.CMPA.half.CMPA = EpwmPeriod/2;
//
//	   // 模式设定
//    EPwm4Regs.AQCTLA.bit.CAU = AQ_SET;             // Set PWM1A on Zero
//	EPwm4Regs.AQCTLA.bit.CAD = AQ_CLEAR;
//
//	EPwm4Regs.ETSEL.bit.SOCAEN = 1;        // Enable SOC on A group
//	EPwm4Regs.ETSEL.bit.SOCASEL = 1;       // Select SOC from time-base counter equal to zero
//	EPwm4Regs.ETPS.bit.SOCAPRD = 1;        // Generate pulse on 1st event
//
//
//	EPwm4Regs.ETSEL.bit.INTEN =INT_DISABLE;
//}
///**
// *@ brief adc采样（pwm触发，采样值通过dma传入内存）初始化
// *@ time
// * */
//void analog_samp_init(AnalogSample_str *p)
//{
//	EALLOW;
//	SysCtrlRegs.HISPCP.all = ADC_MODCLK;	// HSPCLK = SYSCLKOUT/ADC_MODCLK
//	EDIS;
//
//    InitAdc();
//	AdcRegs.ADCTRL1.bit.ACQ_PS = ADC_SHCLK;
//	AdcRegs.ADCTRL1.bit.SEQ_CASC = 1;        // 0 Non-Cascaded Mode
//
//	AdcRegs.ADCTRL2.bit.INT_ENA_SEQ1 = 0x1;
//	AdcRegs.ADCTRL2.bit.EPWM_SOCA_SEQ1 = 1; //这个标志位决定EPWM出发ADC采样
//
//	AdcRegs.ADCTRL3.bit.ADCCLKPS = ADC_CKPS;
//	AdcRegs.ADCTRL3.bit.SMODE_SEL = 0;
//
//
//	//注意，这里需根据实际通道所采数据设置
//	if(num_e >=1)
//		AdcRegs.ADCCHSELSEQ1.bit.CONV00 = 0x5; //ia adc A5
//	if(num_e >=2)
//		AdcRegs.ADCCHSELSEQ1.bit.CONV01 = 0x6; //ib adc A6
//	if(num_e >=3)
//		AdcRegs.ADCCHSELSEQ1.bit.CONV02 = 0x1; //udc adc A1
//	if(num_e >=4)
//		AdcRegs.ADCCHSELSEQ1.bit.CONV03 = 0x2; //uab adc A2
//	if(num_e >=5)
//		AdcRegs.ADCCHSELSEQ2.bit.CONV04 = 0x3; //ubc adc A3
//	if(num_e >=6)
//		AdcRegs.ADCCHSELSEQ2.bit.CONV05 = 0x5;
//	if(num_e >=7)
//		AdcRegs.ADCCHSELSEQ2.bit.CONV06 = 0x6;
//	if(num_e >=8)
//	    AdcRegs.ADCCHSELSEQ2.bit.CONV07 = 0x7;
//
//	AdcRegs.ADCMAXCONV.bit.MAX_CONV1 = num_e - 1;
//
//	AdcRegs.ADCST.all = 0; //clear all flag
//
//    //
//	adc_pwm_init(p->ADCPwmPeriod,USER_PWM_PRESCALE,USER_PWM_HSPCLK);
//
//	//
//	dma_ch1_init(&AdcMirror.ADCRESULT0,(Uint16 *)(p->DstAddr),
//			     num_e-1,
//				 REPEAT_NUM -1,
//				 DMA_SEQ1INT,PERINT_ENABLE,SIXTEEN_BIT,CHINT_ENABLE);
//}
//
//
///**
// *@ brief: adc中断服务函数。配合pwm出发adc采样
// * */
//__interrupt void adc_seq1_isr(void)
//{
//
//	ADCConvertedValue[ADCCountNum][udc_e] = AdcMirror.ADCRESULT0;
//	ADCConvertedValue[ADCCountNum][uab_e] = AdcMirror.ADCRESULT1;
//	ADCConvertedValue[ADCCountNum][ubc_e] = AdcMirror.ADCRESULT2;
//	ADCConvertedValue[ADCCountNum][ia_e]  = AdcMirror.ADCRESULT3;
//	ADCConvertedValue[ADCCountNum][ib_e]  = AdcMirror.ADCRESULT4;
//
//	if(ADCCountNum<REPEAT_NUM-1)
//		ADCCountNum = ADCCountNum+1;
//	else
//		ADCCountNum = 0;
//
//	AdcRegs.ADCTRL2.bit.RST_SEQ1 = 1;         // Reset SEQ1
//	AdcRegs.ADCST.bit.INT_SEQ1_CLR = 1;       // Clear INT SEQ1 bit
//    PieCtrlRegs.PIEACK.all = PIEACK_GROUP1;
//}
///**
// *@ brief adc采样（pwm触发，采样值通中断获得
// *@ time
// * */
//void analog_samp_init2(AnalogSample_str *p)
//{
//	EALLOW;
//	SysCtrlRegs.HISPCP.all = ADC_MODCLK;	// HSPCLK = SYSCLKOUT/ADC_MODCLK
//	EDIS;
//
//    InitAdc();
//	AdcRegs.ADCTRL1.bit.ACQ_PS = ADC_SHCLK;
//	AdcRegs.ADCTRL1.bit.SEQ_CASC = 1;        // 0 Non-Cascaded Mode
//
//	AdcRegs.ADCTRL2.bit.INT_ENA_SEQ1 = 0x1;
//	AdcRegs.ADCTRL2.bit.EPWM_SOCA_SEQ1 = 1; //这个标志位决定EPWM出发ADC采样
//
//	AdcRegs.ADCTRL3.bit.ADCCLKPS = ADC_CKPS;
//	AdcRegs.ADCTRL3.bit.SMODE_SEL = 0;
//
//
//	//注意，这里需根据实际通道所采数据设置
//	if(num_e >=1)
//		AdcRegs.ADCCHSELSEQ1.bit.CONV00 = 0x5; //ia adc A5
//	if(num_e >=2)
//		AdcRegs.ADCCHSELSEQ1.bit.CONV01 = 0x6; //ib adc A6
//	if(num_e >=3)
//		AdcRegs.ADCCHSELSEQ1.bit.CONV02 = 0x1; //udc adc A1
//	if(num_e >=4)
//		AdcRegs.ADCCHSELSEQ1.bit.CONV03 = 0x2; //uab adc A2
//	if(num_e >=5)
//		AdcRegs.ADCCHSELSEQ2.bit.CONV04 = 0x3; //ubc adc A3
//	if(num_e >=6)
//		AdcRegs.ADCCHSELSEQ2.bit.CONV05 = 0x5;
//	if(num_e >=7)
//		AdcRegs.ADCCHSELSEQ2.bit.CONV06 = 0x6;
//	if(num_e >=8)
//	    AdcRegs.ADCCHSELSEQ2.bit.CONV07 = 0x7;
//
//	AdcRegs.ADCMAXCONV.bit.MAX_CONV1 = num_e - 1;
//
//	EALLOW;	// This is needed to write to EALLOW protected registers
//	PieVectTable.ADCINT = &adc_seq1_isr;
//	EDIS;   // This is needed to disable write to EALLOW protected registers
//
//// Enable CPU int1 which is connected to CPU-Timer 0
//	IER |= M_INT1;
//
//// Enable TINT0 in the PIE: Group 1 interrupt 7
//	PieCtrlRegs.PIEIER1.bit.INTx6 = 1;
//
//
//	AdcRegs.ADCST.all = 0; //clear all flag
//
//	AdcRegs.ADCST.all = 0; //clear all flag
//
//    //
//	adc_pwm_init(p->ADCPwmPeriod,USER_PWM_PRESCALE,USER_PWM_HSPCLK);
//
//}
//
///**
// *@ brief: 采样数据处理（滤波）函数。pwm+dma和pwm+中断两种方式均采用这种滤波函数
// *@ time:
// * */
//void analog_samp_data_proc(AnalogSample_str *p)
//{
//	int i = 0,j = 0;
//	Uint16 TempMax,TempMin;
//	Uint16 Sum;
//	Uint16 Max,Min;
//
////	//这里定义了一个二维数组指针，方便对原数据处理，否则后面处理时表达式太长，不利于阅读。
////	//考虑是否可以将
////	Uint16 (*p_AdcMirror)[num_e];
////	p_AdcMirror = (Uint16 (*)[num_e])(p->DstAddr);
//
//	for(i=0;i<num_e;i++)
//	{
//		Max = 0;
//		Min = 0;
//		Sum = 0;
//		for(j=1;j<REPEAT_NUM;j++)
//		{
//			if((p->DstAddr)[Max][i]<(p->DstAddr)[j][i])
//				Max = j;
//			if((p->DstAddr)[Min][i]>(p->DstAddr)[j][i])
//				Min = j;
//		}
//		//交换位置
//		TempMax = (p->DstAddr)[0][i];
//		TempMin = (p->DstAddr)[1][i];
//		(p->DstAddr)[0][i] = (p->DstAddr)[Max][i];
//		(p->DstAddr)[1][i] = (p->DstAddr)[Min][i];
//		(p->DstAddr)[Max][i] = TempMax;
//		(p->DstAddr)[Min][i] = TempMin;
//
//		for(j=2;j<REPEAT_NUM;j++)
//			Sum = Sum +(p->DstAddr)[j][i];
//		p->ADCValue[i] = Sum/((float)(REPEAT_NUM - 2));
//	}
//	//直流电压通道ADC值低通滤波
//	p->ADCValue[udc_e] = p->ADCValue[udc_e]*p->VoltSampFiltTime + p->VoltSampFiltLast*(1-p->VoltSampFiltTime);
//	p->VoltSampFiltLast = p->ADCValue[udc_e];
//}
///**
// *@ brief:采样值计算函数 ，将adc值转换为实际的被测值
// * */
//void analog_samp_read(AnalogSample_str *p)
//{
//	Uint16 i;
//	for(i=0;i<num_e;i++)
//		p->MeasVal[i] = p->ADCValue[i] * p->SampKp[i] + p->SampOffset[i];
//}

/*=====================================================================
 *@ 为优化adc采样效率，下面代码较为固化，效率更高
 *@ 采样通道为4路，适用于电机控制
 * ===================================================================*/
void adc_acc_init(AnalogSampAcc_str *p)
{

    InitAdc();

    AdcRegs.ADCTRL1.all = ADCTRL1_INIT_STATE;	// Set up ADCTRL1 register

    AdcRegs.ADCTRL2.all = ADCTRL2_INIT_STATE; 	// Set up ADCTRL2 register

    AdcRegs.ADCTRL3.bit.ADCCLKPS = 12;     		// Set up ADCTRL3 register     ADCCLK=75/(2*12*1)=3.125MHz
    AdcRegs.ADCTRL3.bit.SMODE_SEL = 0;

	AdcRegs.ADCMAXCONV.bit.MAX_CONV1 = 15; // Specify three conversions   value=converted channel number - 1
    AdcRegs.ADCCHSELSEQ1.all = p->ChSelect;     // Configure channel selection (|CONV03|CONV02|CONV01|CONV00|)
    AdcRegs.ADCCHSELSEQ2.all = p->ChSelect;
    AdcRegs.ADCCHSELSEQ3.all = p->ChSelect;
    AdcRegs.ADCCHSELSEQ4.all = p->ChSelect;
	AdcRegs.ADCST.all = 0; //clear all flag


//	EALLOW;
//	SysCtrlRegs.HISPCP.all = ADC_MODCLK;	// HSPCLK = SYSCLKOUT/ADC_MODCLK
//	EDIS;
//
//    InitAdc();
//	AdcRegs.ADCTRL1.bit.ACQ_PS = ADC_SHCLK;
//	AdcRegs.ADCTRL1.bit.SEQ_CASC = 1;        // 0 Non-Cascaded Mode
//
//	AdcRegs.ADCTRL2.bit.INT_ENA_SEQ1 = 0x1;
//	AdcRegs.ADCTRL2.bit.EPWM_SOCA_SEQ1 = 1; //这个标志位决定EPWM出发ADC采样
//
//	AdcRegs.ADCTRL3.bit.ADCCLKPS = ADC_CKPS;
//	AdcRegs.ADCTRL3.bit.SMODE_SEL = 0;
//
//	AdcRegs.ADCMAXCONV.bit.MAX_CONV1 = 15; // Specify three conversions   value=converted channel number - 1
//    AdcRegs.ADCCHSELSEQ1.all = p->ChSelect;     // Configure channel selection (|CONV03|CONV02|CONV01|CONV00|)p->ChSelect
//    AdcRegs.ADCCHSELSEQ2.all = p->ChSelect;
//    AdcRegs.ADCCHSELSEQ3.all = p->ChSelect;
//    AdcRegs.ADCCHSELSEQ4.all = p->ChSelect;
//	AdcRegs.ADCST.all = 0; //clear all flag
//
//	adc_pwm_init(p->ADCPwmPeriod,USER_PWM_PRESCALE,USER_PWM_HSPCLK);
}

void adc_acc_read(AnalogSampAcc_str *p)
{
	Uint16 i;
	for(i=0;i<4;i++)
		(p->MeasVal)[i] = p->ADCValue[i] * p->SampKp[i] + p->SampOffset[i];
}

///**
// * @brief  采样滤波函数
// * @note
// * @time   2019.11.26
// * @author SongtaoLi
// * */
//void adc_acc_data_proc(AnalogSampAcc_str *p)
//{
//
//	int i = 0,j = 0,k;
//	Uint16 *p_AdcMirror;
//	Uint16 Sum;
//	p_AdcMirror = (Uint16 *)(&AdcMirror);
//	Uint16 Max,Min;
//
//	// Wait until ADC conversion is completed
//	while (AdcRegs.ADCST.bit.SEQ1_BSY == 1)
//	{};
//
//	for(i = 0;i<4;i++)
//	{
//		ADCConvertedValue[0][i] = *(p_AdcMirror + 4*i);
//		ADCConvertedValue[1][i] = *(p_AdcMirror + 4*i +1);
//		ADCConvertedValue[2][i] = *(p_AdcMirror + 4*i +2);
//		ADCConvertedValue[3][i] = *(p_AdcMirror + 4*i +3);
//	}
//	for(i =0;i<4;i++)
//	{
//		Max = 0;
//		Min = 0;
//		Sum = 0;
//		k = 0;
//		for(j = 1;j<4;j++)
//		{
//			if(ADCConvertedValue[i][Max]<ADCConvertedValue[i][j])
//				Max = j;
//			if(ADCConvertedValue[i][Min]>ADCConvertedValue[i][j])
//				Min = j;
//		}
//		if(Max!=Min)
//		{
//			for(k=0;k<4;k++)
//			{
//				if((k!=Max) && ((k!=Min)))d
//					Sum  = Sum + ADCConvertedValue[i][k];
//			}
//			(p->ADCValue)[i] = Sum*0.5f;
//		}
//		else
//			(p->ADCValue)[i] = ADCConvertedValue[i][0];
//
//	}
//
//	AdcRegs.ADCTRL2.bit.RST_SEQ1 = 1;         // Reset SEQ1;
//	AdcRegs.ADCTRL2.bit.SOC_SEQ1 = 1;      //Star New SEQ1;
//}
/**
 * @brief  采样滤波函数，优化
 * @note
 * @time   2019.11.26
 * @author SongtaoLi
 * */
void adc_acc_data_proc2(AnalogSampAcc_str *p)
{

	int i = 0;
	Uint16 Sum;
	Uint16 Max,Min;
	Uint16 *p_AdcMirror = (Uint16 *)(&AdcMirror);
	// Wait until ADC conversion is completed
	while (AdcRegs.ADCST.bit.SEQ1_BSY == 1)
	{};

	for(i =0;i<3;i++)
	{
		Max = 0;
		Min = 0;
		Sum = 0;


		if(p_AdcMirror[i+4]>p_AdcMirror[i])
			Max = 4;
		else
			Min = 4;
		if(p_AdcMirror[i+8]>p_AdcMirror[i+Max])
			Max = 8;
		else
			if(p_AdcMirror[i+8]<p_AdcMirror[i+Min])
				Min =8;
		if(p_AdcMirror[i+12]>p_AdcMirror[i+Max])
			Max  = 12;
		else
			if(p_AdcMirror[i+12]<p_AdcMirror[i+Min])
				Min = 12;

		Sum = p_AdcMirror[i] + p_AdcMirror[i+4] + p_AdcMirror[i+8] + p_AdcMirror[i+12] - p_AdcMirror[i+Max] - p_AdcMirror[i+Min];

		(p->ADCValue)[i] = Sum>>1;

	}
	//直流电压通道ADC值低通滤波
	p->ADCValue[udc_e] = p->ADCValue[udc_e]*p->VoltSampFiltTime + p->VoltSampFiltLast*(1-p->VoltSampFiltTime);
	p->VoltSampFiltLast = p->ADCValue[udc_e];

	AdcRegs.ADCTRL2.bit.RST_SEQ1 = 1;         // Reset SEQ1;
	AdcRegs.ADCTRL2.bit.SOC_SEQ1 = 1;      //Star New SEQ1;
}
/**
 * @brief  采样滤波函数，优化
 * @note
 * @time   2020.12.22
 * @author SongtaoLi
 * */
void adc_acc_data_proc3(AnalogSampAcc_str *p)
{

	int i;
	Uint16 Sum;
	Uint16 val1,val2,val3,val4,Max,Min;
	Uint16 *p_AdcMirror = (Uint16 *)(&AdcMirror);
	// Wait until ADC conversion is completed
	while (AdcRegs.ADCST.bit.SEQ1_BSY == 1)
	{};

	for(i =0;i<4;i++)
	{
		Max = 0;
		Min = 0;
		Sum = 0;
		val1 = p_AdcMirror[i];
		val2 = p_AdcMirror[i+4];
		val3 = p_AdcMirror[i+8];
		val4 = p_AdcMirror[i+12];

		if(val2>val1)
			Max = 4;
		else
			Min = 4;
		if(val3>p_AdcMirror[i+Max])
			Max = 8;
		else
			if(val3<p_AdcMirror[i+Min])
				Min =8;
		if(val4>p_AdcMirror[i+Max])
			Max  = 12;
		else
			if(val4<p_AdcMirror[i+Min])
				Min = 12;

		Sum = val1 + val2 + val3 + val4 - p_AdcMirror[i+Max] - p_AdcMirror[i+Min];

		(p->ADCValue)[i] = Sum*0.5f;//Sum>>1;

	}
	//直流电压通道ADC值低通滤波
	p->ADCValue[udc_e] = p->ADCValue[udc_e]*p->VoltSampFiltTime + p->VoltSampFiltLast*(1.0f-p->VoltSampFiltTime);
	p->VoltSampFiltLast = p->ADCValue[udc_e];

	AdcRegs.ADCTRL2.bit.RST_SEQ1 = 1;         // Reset SEQ1;
	AdcRegs.ADCTRL2.bit.SOC_SEQ1 = 1;      //Star New SEQ1;
}
