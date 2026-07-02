/*
 * main.c
 * @brief:相比v.1.6版本修改地方：
 *（1）添加基于高频信号注入以及apa在线参数辨识的算法
 *（2）
 *（3）
 * @note :自Platform_Motor_Parameter_V_3版本后，电机相序调整，编码器极性设置需要反相。因此Platform_PMSM_V1_2版本及其之前的代码均不能直接运行！！！
 * @time :2021.1.2
 */
/*============外设头文件==================*/
#include "pll.h"
#include "cpu_timer.h"
#include "PWM_G.h"
#include "qep.h"
#include "analog_sample.h"
#include "sci.h"
#include "ANO_DT.h"

/*============算法头文件==================*/
#include "ramp_cntl.h"
#include "svgen.h"
#include "ipark.h"
#include "gate2pwm.h"
#include "param.h"
#include "volt_calc.h"
#include "park.h"
#include "clarke.h"
#include "pid.h"
#include "pm_forward_volt.h"
#include "cpx_crt_reg.h"
//#include "emf.h"
#include "smo.h"
#include "pre_filter.h"
//#include "smo_af.h"
#include "filters.h"
#include "FluxActive.h"
//#include "td.h"
//#include "LPF.h"
//#include "AdaptiveModel.h"

#include "apa_pmsm.h"
#include "sogi.h"

/*========关于各个时间周期说明========================================================================================
 * SYS_PERIOD           整个系统的时间基准，步长最小，timer0基准时钟，是所有的定时均由此分频得来
 * CONTROL_PERIOD       控制系统时间周期
 * SAMPLE_PERIOD        采样周期
 * SPEED_SAMPLE_PERIOD  速度采样周期
 * ===================================================================================================================*/

#define USER_PWM_PERIOD     400           // us
#define USER_PWM_PRESCALE   TB_CLKDIV2
#define USER_PWM_HSPCLK     TB_HSPCLKDIV2

#define SYS_PERIOD          50  //us

#define CONTROL_PERIOD      (USER_PWM_PERIOD/2) //us
#define TS_CONTROL          (CONTROL_PERIOD*0.000001f)

#define TS_OBSERVE          (100*0.000001f)

#define SAMPLE_PERIOD       50    //us
#define TS_SAMPLE           (SAMPLE_PERIOD*0.000001f)

#define SPEED_SAMPLE_PERIOD 5000  //us
#define TS_SPEED            (SPEED_SAMPLE_PERIOD*0.000001f)

#define ENABLE              1
#define DISABLE             0
#define CALIBRATION_ENABLE  DISABLE

#define BUILDLEVEL0         0       //AD校正
#define BUILDLEVEL1         1       //电流环测试
#define BUILDLEVEL2         2       //矢量控制
#define BUILDLEVEL3         3       //速度、位置观测
#define BUILDLEVEL4         4       //电机参数在线辨识
#define BUILDLEVEL          BUILDLEVEL3

long int TimeStamp = 0;  //系统时间戳
long int TimeStamp2 = 0; //系统时间戳分频后的时间戳

//int SamplePrescaler = SAMPLE_PERIOD/SYS_PERIOD;//观测算法分频系数
int SpeedLoopPrescaler = SPEED_SAMPLE_PERIOD/CONTROL_PERIOD; //速度环分频系数
int SpeedLoopCount = 0;  //速度环执行系数

void basic_control(void);
void observe_control(void);
void motor_param_cal(void);

/*=======================硬件相关变量==============================*/
//pwm模块变量
PWMGEN_str PWMModel = THREE_PWM_DEFAULTS;

//定时器0模块变量
CpuTimer_str CpuTimer0Model = CPU_TIMER_DEFAULTS;

////定时器1模块变量
//CpuTimer_str CpuTimer1Model = CPU_TIMER_DEFAULTS;

//qep模块变量
POSSPEED  QEPModel = POSSPEED_DEFAULTS;

//模拟信号变量
AnalogSampAcc_str AnalogSampAccModel =  ANALOG_SAMP_ACC_DEFAULTS;

//sci模块
SCI_str  SciBModel = SCI_B_DEFAULTS;

////上位机数据发送模块
//frame_3_t    frame_3       = FEAME_3_DEFAULTS;

//MCU通信
frame_5_t    frame_5       = FEAME_5_DEFAULTS;

//极性输出模块
GATE2PWM    GatePWMModel = GATE2PWM_DEFAULTS;
/*=======================算法相关变量==============================*/


////d轴电流环模块
//pid_str  IdLoop = PID_DEFAULTS;
//
////q轴电流环模块
//pid_str  IqLoop = PID_DEFAULTS;

////前馈电压模块
//PMForwardVolt_str ForwardModel = PM_FORWARD_VOLT_DEFAULTS;

////极性输出模块
//GATE2PWM    GatePWMModel = GATE2PWM_DEFAULTS;

/*---------------------基本控制------------------------*/
//七段SVPWM模块
Svgen_str    SvgenModel = SVGEN_DEFAULTS;

//prak反变换模块
Ipark_str   VoltIparkModel = IPARK_DEFAULTS;

//prak模块
Park_str    CurrParkModel = PARK_DEFAULTS;
////prak模块
//Park_str    CurrParkTest = PARK_DEFAULTS;

//clark模块
Clarke_str CurrClarkModel = CLARKE_DEFAULTS;

//速度环模块
pid_str SpeedLoop = PID_DEFAULTS;

//电流环控制器
cur_reg_str CurRegModel = CUR_REG_DEFAULTS;

/*-------对比测试---------*/
//d轴电流环模块
pid_str  IdLoop = PID_DEFAULTS;

//q轴电流环模块
pid_str  IqLoop = PID_DEFAULTS;

//前馈电压模块
PMForwardVolt_str ForVoltModule = PM_FORWARD_VOLT_DEFAULTS;


/*--------------------速度位置观测------------------------*/
//电压重构模块
PHASEVOLTAGE VoltResModel = PHASEVOLTAGE_DEFAULTS;

//锁相环模块
PLL_str    PLLModel = PLL_DEFAULTS;

//反电动势park变换
Park_str   ParkEmf  = PARK_DEFAULTS;
Park_str   ParkEmfTest  = PARK_DEFAULTS;

//pre-filter 模块
PreFilter_str PreFilterIq= PRE_FILTER_DEFAULTS;
PreFilter_str PreFilterId= PRE_FILTER_DEFAULTS;
PreFilter_str prefilter_test_d = PRE_FILTER_DEFAULTS;
PreFilter_str prefilter_test_q = PRE_FILTER_DEFAULTS;

//smo eemf模块
SMO_str     SMOModel = SMO_DEFAULTS;

//低通滤波器
first_order_lowpass_back_euler_str lp_id = FIR_ODE_LP_BE_DEFAULTS;
first_order_lowpass_back_euler_str lp_iq = FIR_ODE_LP_BE_DEFAULTS;
first_order_lowpass_back_euler_str lp_we_est = FIR_ODE_LP_BE_DEFAULTS;
first_order_lowpass_back_euler_str lp_emf_q = FIR_ODE_LP_BE_DEFAULTS;
first_order_lowpass_back_euler_str lp_emf_d = FIR_ODE_LP_BE_DEFAULTS;

//扩展反电动势观测器模块
//EMF_str       EMFModel      = EMF_DEFAULTS;
//float EmfKp = 30;
//float EmfKi = 300;
// smo af eemf模块
//SMO_AF_str  smo_af = SMO_AF_DEFAULTS;

Flux   FluxModule = Default_Active;
//Adaptive_Model AdaptiveModule = Default_Active2;

Park_str VoltPark = PARK_DEFAULTS;

//td_discrete_str td_disc_iq = TD_DISCRETE_DEFAULTS;
//td_discrete_str td_disc_iq_iq = TD_DISCRETE_DEFAULTS;
//td_continuous_str td_cont_iq = TD_CONTINUOUS_DEFAULTS;


//LP_Filter  LowPass = Default_LPF;


//测试用模块
Ipark_str   IparkTest = IPARK_DEFAULTS;

//Park_str    ParkTest = PARK_DEFAULTS;

////clarke测试
//Clarke_str ClarkeTest = CLARKE_DEFAULTS;

/*----------参数测量模块----------*/
//apa算法
apa_str apa_pmsm = APA_PMSM_DEFAULTS;
float Ts_o = TS_OBSERVE;
//采用带通滤波器 激励信号提取
second_order_bandpass_tusrin_str d_u_bp = SEC_ODE_BP_TUS_DEFAULTS;
second_order_bandpass_tusrin_str q_u_bp = SEC_ODE_BP_TUS_DEFAULTS;
second_order_bandpass_tusrin_str d_i_bp = SEC_ODE_BP_TUS_DEFAULTS;
second_order_bandpass_tusrin_str q_i_bp = SEC_ODE_BP_TUS_DEFAULTS;
//采用sogi重建beta相，用于计算幅值
sogi_str d_u_sogi = SOGI_DEFAULTS;
sogi_str q_u_sogi = SOGI_DEFAULTS;
sogi_str d_i_sogi = SOGI_DEFAULTS;
sogi_str q_i_sogi = SOGI_DEFAULTS;
// 注入电流信号产生模块
RampCntl_str  d_i_Ramp = RAMPCNTL_DEFAULTS;
RampCntl_str  q_i_Ramp = RAMPCNTL_DEFAULTS;
float d_i_amp;
float q_i_amp;
float d_u_amp;
float q_u_amp;
float d_i_inject_amp;
float q_i_inject_amp;
float d_i_inject;
float q_i_inject;
Uint16 inject_enable = 0;

/*
 * @brief 控制周期测试IO
 * @note
 * */
void test_gpio_init()
{
	EALLOW;

    //测试IO配置
    GpioCtrlRegs. GPBMUX2.bit.GPIO58 = 0;
    GpioCtrlRegs. GPBMUX2.bit.GPIO59 = 0;

    GpioCtrlRegs.GPBPUD.bit.GPIO58 = 0;
    GpioCtrlRegs.GPBDIR.bit.GPIO58 = 1;

    GpioCtrlRegs.GPBPUD.bit.GPIO59 = 0;
    GpioCtrlRegs.GPBDIR.bit.GPIO59 = 1;

    EDIS;

    GpioDataRegs.GPBDAT.bit.GPIO58 = 1;
    GpioDataRegs.GPBDAT.bit.GPIO59 = 1;

}
#if BUILDLEVEL==BUILDLEVEL0

/**
 * @biref:模拟信号采样采样系数计算
 * @note:
 * @time:2020.10.22
 * */
//参数测量需要用到的变量
#define MEAS_CHANNEL   4  //测量通道数
#define MEAS_NUM       2  //每个通道采样组数

#define SAMPLE_MIN     0  //采样通道采集的最小数据值组
#define SAMPLE_MAX     1  //采样通道采集的最大数据值组
#define SAMPLE_TEST    2  //采样通道测试组
#define FLAG_TRUE      1  //
#define FLAG_FALSE     0  //

float Meas[MEAS_CHANNEL][MEAS_NUM];              //真实值
float MeasLatch[MEAS_CHANNEL][MEAS_NUM];         //真实值锁存值
float ADCValueCali[MEAS_CHANNEL][MEAS_NUM]; //ADC值
int   ChannelName = 0;   //通道名
Uint16   ChannelStatus = 0; //0 通道值最小  1通道值最大
int   RealChangeFlag[MEAS_CHANNEL][MEAS_NUM]; //真实值改变标志位
int   DataSampleFlag[MEAS_CHANNEL][MEAS_NUM]; //真实值改变标志位
int   GateStatus = 0;
int   ExperimentStatus =  0;
void sample_cali_2(void)
{
    long int TimeCounter = 0;
	float ADCSum = 0;
    Uint16   i,k;

    //校正前将数据清零
    if(ExperimentStatus==0)
    {
    	for(i=0;i<MEAS_CHANNEL;i++)
    	{
    		for(k=0;k<MEAS_NUM;k++)
    		{
    			Meas[i][k] = 0;
    			MeasLatch[i][k] = 0;
    			ADCValueCali[i][k] = 0;
    			RealChangeFlag[i][k] = 0;
    			DataSampleFlag[i][k] = 0;

    		}
    		AnalogSampAccModel.SampKp[i] = 0;
    		AnalogSampAccModel.SampOffset[i] = 0;
    	}
    }


    while(ExperimentStatus==0)
    {
    	//生成测试条件
    	switch(ChannelName)
    	{
    		//pwm极性反相
    		case ia_e:  \
    			if(ChannelStatus==SAMPLE_MIN) GateStatus=3;else if(ChannelStatus==SAMPLE_MAX) GateStatus=4; else if(ChannelStatus==SAMPLE_TEST) GateStatus=5; else GateStatus=0; break;
    		case ib_e:  \
    			if(ChannelStatus==SAMPLE_MIN) GateStatus=5;else if(ChannelStatus==SAMPLE_MAX) GateStatus=2; else if(ChannelStatus==SAMPLE_TEST) GateStatus=6; else GateStatus=0; break;
    		case udc_e: \
                break;
    		case uab_e: \
    		    if(ChannelStatus==SAMPLE_MIN) GateStatus=3;else if(ChannelStatus==SAMPLE_MAX) GateStatus=4; else if(ChannelStatus==SAMPLE_TEST) GateStatus=0; else GateStatus=0; break;
    		default: break;
    	}


        //数据采集
    	if(ExperimentStatus<=uab_e)  //防止输入值错误
    	{
        	if(ChannelStatus == SAMPLE_MIN || ChannelStatus ==SAMPLE_MAX)  //测试状态才能装载数据
        	{
            	if(Meas[ChannelName][ChannelStatus]!= MeasLatch[ChannelName][ChannelStatus]) //真实值更改
            	{
            		RealChangeFlag[ChannelName][ChannelStatus] = FLAG_TRUE;
            		MeasLatch[ChannelName][ChannelStatus] = Meas[ChannelName][ChannelStatus];
            	}


            	if(RealChangeFlag[ChannelName][ChannelStatus]  == FLAG_TRUE)             //如果真实值更改
             	{
            		//真实值发生改变后首先延迟一段时间
            		TimeCounter = TimeStamp;
            		while(TimeStamp - TimeCounter < 500 ); //延迟500个定时周期
             		//记录数据,取100组数据之和
            		ADCSum = 0;
            		for(i = 0;i<2000;i++)
            		{
            			TimeCounter = TimeStamp;
            			while(TimeStamp - TimeCounter < 10 ); //延迟100个定时周期采集一次数据
            			//处理ADC采集的数据
            	    	ADCSum =  ADCSum + AnalogSampAccModel.ADCValue[ChannelName];
            		}
            		ADCValueCali[ChannelName][ChannelStatus] = ADCSum / 2000.0f;
            		//清除数据更改标志位，置位数据采集标志位
            		RealChangeFlag[ChannelName][ChannelStatus] = FLAG_FALSE;
            		DataSampleFlag[ChannelName][ChannelStatus] = FLAG_TRUE;
            		//如果通道的两组数据采集完成，计算该通道的采样系数
            		if(DataSampleFlag[ChannelName][SAMPLE_MIN] == FLAG_TRUE && DataSampleFlag[ChannelName][SAMPLE_MIN] == FLAG_TRUE)
            		{
            			AnalogSampAccModel.SampKp[ChannelName] = (Meas[ChannelName][SAMPLE_MAX]         - Meas[ChannelName][SAMPLE_MIN]) / \
            					                              (ADCValueCali[ChannelName][SAMPLE_MAX] - ADCValueCali[ChannelName][SAMPLE_MIN]);
            			AnalogSampAccModel.SampOffset[ChannelName] = Meas[ChannelName][SAMPLE_MAX] - AnalogSampAccModel.SampKp[ChannelName] \
    											                 *ADCValueCali[ChannelName][SAMPLE_MAX];
            		}
            	}//测量值更改标志位结束
        	}//数据采集结束
    	}
    }//while(1)结束
}
#endif

/**
 * @brief:零漂校正函数
 * @note:
 * @time:20.10.22
 * */
Uint16 CaliFlag = 1;
void zero_drift_cali(void)
{
	int i,k;
	long int TimeCounter;
	float ADCSum;
	float ADCValAver[num_e];
	if(CaliFlag == 1)
	{
		//每次采样100个中断周期
		TimeCounter = TimeStamp;
		while(TimeStamp-TimeCounter<20000);
		for(i = 0;i< udc_e;i++)
		{
			if(i!=udc_e)
			{
				ADCSum = 0;
				for(k = 0;k<2000;k++) //200次累加
				{
					//每次采样100个中断周期
					TimeCounter = TimeStamp;
					while(TimeStamp-TimeCounter<50);
					//采集数据并求和
		//	    	AnalogSampModel.data_proce(&AnalogSampModel); 输出处理函数在中断服务函数中
			    	ADCSum =  ADCSum + AnalogSampAccModel.ADCValue[i];
				}
				//200个数据采集结束后求平均值
				ADCValAver[i] = ADCSum/2000.0f;
				AnalogSampAccModel.SampOffset[i] = -AnalogSampAccModel.SampKp[i]* ADCValAver[i];//这里是简化了的
			}

		}
		CaliFlag = 0;
	}

}

/**
 * @brief 主函数
 * @note  完成硬件及软件模块初始化
 * @time
 * */
#define IDLOOP_MAX 80
#define IQLOOP_MAX 120 //d轴电流环输出偏大是因为在q轴电流动态变化往往比d轴大，因此需要更大的限幅值
#define SLOOP_MAX 6.0
#define SLOOP_MIN -4.0

void main(void)
{
	
/*======================硬件相关初始化=========================*/
	InitSysCtrl();

	DINT;

	InitPieCtrl();

	IER = 0x0000;
	IFR = 0x0000;

	InitPieVectTable();

	//PWM模块初始化
	PWMModel.MyPeriod = USER_PWM_PERIOD ;
	PWMModel.MyDeadTime = 2.0f;
	PWMModel.MyPrescale = USER_PWM_PRESCALE;
	PWMModel.MyHspClk = USER_PWM_HSPCLK;
	PWMModel.init(&PWMModel);
    //大周实验台GPIO31为PWM输出允许控制IO,低电平时PWM输出
	EALLOW;
    GpioCtrlRegs.GPAMUX2.bit.GPIO31 = 0;
    GpioCtrlRegs.GPAPUD.bit.GPIO31 = 0;
    GpioCtrlRegs.GPADIR.bit.GPIO31 = 1;
    EDIS;
    GpioDataRegs.GPADAT.bit.GPIO31 = 1;


	//CPU定时器0初始化
	CpuTimer0Model.Period = SYS_PERIOD;
	CpuTimer0Model.init(&CpuTimer0Model);

	frame_5.send_byte = scib_xmit;
	//SCIC 模初始化
	SciBModel.Baud =  468750; //937500
	SciBModel.gpio_init();
	SciBModel.fifo_init();
	SciBModel.model_init(&SciBModel);

	//qep模块初始化
	QEPModel.LineEncoder = 3600;
	QEPModel.pole_pairs = 2;
	QEPModel.cal_angle = 5660; //5640 5660
	QEPModel.CalPrescaler = SPEED_SAMPLE_PERIOD/SAMPLE_PERIOD;   //Ts_SAMPLE * QEPModel.CalPrescaler计算一次转速
	QEPModel.MaxPosCount = 4 * QEPModel.LineEncoder;
	QEPModel.Scaler_pr =  8789062.5f/4.0f/(1<<CCPS_NUM);
	QEPModel.Scaler_fr =  60.0f/QEPModel.MaxPosCount/(QEPModel.CalPrescaler*TS_SAMPLE);
	QEPModel.FilterT = TS_SAMPLE/(TS_SAMPLE+ 1/(BI_PI*20)) ; //滤波系数计算 TS为采样时间 ;50为转折频率
	QEPModel.init(&QEPModel);   // Initializes eQEP for frequency calculation in FREQCAL_Init(void)function in Example_EPwmSetup.c


	//adc加速采样模式
	//adc采样模式
	AnalogSampAccModel.ADCPwmPeriod      = SAMPLE_PERIOD/2;
    AnalogSampAccModel.SampKp[ia_e]      = -0.0177421f;     // -0.01786441  -0.0176989   -0.0177421
    AnalogSampAccModel.SampOffset[ia_e]  =  39.501935f;     //  39.79296     39.399862   39.501935
    AnalogSampAccModel.SampKp[ib_e]      = -0.0178571f;     // -0.0179385f  -0.0179082   -0.0178571
    AnalogSampAccModel.SampOffset[ib_e]  =  40.28847f;      //  40.47837     40.4027661   40.28847
    AnalogSampAccModel.SampKp[udc_e]     =  0.2576126f;     //  0.2585255    0.259866     0.2576126
    AnalogSampAccModel.SampOffset[udc_e] = -2.760742f;      // -2.828125    -2.7228767   -2.760742
    AnalogSampAccModel.SampKp[uab_e]     =  0.3544286f;     //  0.3537906    0.3540781    0.3544286
    AnalogSampAccModel.SampOffset[uab_e] = -800.4695f;      // -799.0361    -799.82889   -800.4695
    AnalogSampAccModel.VoltSampFiltTime = TS_SAMPLE/(TS_SAMPLE+ 1/(BI_PI*20));
    AnalogSampAccModel.init(&AnalogSampAccModel);


/*======================算法相关初始化=========================*/
#if BUILDLEVEL == BUILDLEVEL0
    //	GatePWMModel.DUTY = 0;
#elif BUILDLEVEL>=BUILDLEVEL1
	//速度环初始化
	SpeedLoop.Kp = 0.5f;
	SpeedLoop.Ki = 2;//2.0f;
	SpeedLoop.IntegUpper =  SLOOP_MAX;
	SpeedLoop.IntegLower = -SLOOP_MAX;
	SpeedLoop.OutMax =  SLOOP_MAX;
	SpeedLoop.OutMin =  SLOOP_MIN;
	SpeedLoop.Ts = TS_SPEED;

	//电流环控制器
	CurRegModel.Ld = LD;
	CurRegModel.Lq = LQ;
	CurRegModel.R  = RS;//RS+2
	CurRegModel.Ts = TS_CONTROL;
	CurRegModel.Kd = 10;//3 6.8 (LD+LQ)*50*2*PI  7.2  带宽50*pi计算出的理论值:17.8146
	CurRegModel.init(&CurRegModel);

	/*--------------电流环对比测试-----------------*/
	//电流环参数是基于 Ld=0.5 Lq=0.18 R=2.1 带宽wb=50*pi计算得来  PI积分钳位采用动态钳位方式
	//d轴电流环初始化
    IdLoop.Kp = 7.85398;//8.0
    IdLoop.Ki = 329.86;//40
	IdLoop.IntegUpper =  IDLOOP_MAX;
	IdLoop.IntegLower = -IDLOOP_MAX;
	IdLoop.OutMax =  IDLOOP_MAX;
	IdLoop.OutMin = -IDLOOP_MAX;
	IdLoop.Ts = TS_CONTROL;
	//q轴电流环初始化
    IqLoop.Kp = 28.274;//8.0
    IqLoop.Ki = 329.86; //40
	IqLoop.IntegUpper =  IQLOOP_MAX;
	IqLoop.IntegLower = -IQLOOP_MAX;
	IqLoop.OutMax =  IQLOOP_MAX;
	IqLoop.OutMin = -IQLOOP_MAX;
	IqLoop.Ts = TS_CONTROL;
	//前馈电压初始化  前馈计算直接计算，没有采用结构体的形式
	ForVoltModule.Ld = LD;
	ForVoltModule.Lq = LQ;
	ForVoltModule.Phif = PHIF;
	ForVoltModule.Rs = RS;

	/*----------电流反馈滤波器-----------*/
	lp_id.Ts = TS_SAMPLE;//TS_SAMPLE
	lp_id.omega = 250*PI;
	lp_id.init(lp_id);

	lp_iq.Ts = TS_SAMPLE;//TS_SAMPLE
	lp_iq.omega = 250*PI;
	lp_iq.init(lp_iq);

/*=============观测部分初始化==============*/
	//速度观测滤波
	lp_we_est.Ts = TS_OBSERVE;
	lp_we_est.omega = 40*PI;
	lp_we_est.init(&lp_we_est);

	lp_emf_q.Ts = TS_OBSERVE;
    lp_emf_q.omega = 250*PI;
    lp_emf_q.init(&lp_emf_q);
	lp_emf_d.Ts = TS_OBSERVE;
    lp_emf_d.omega = 250*PI;
    lp_emf_d.init(&lp_emf_d);

	//PLl参数
	PLLModel.LF.Kp = 50;//6    21.2
	PLLModel.LF.Ki = 600;//300  636.4
	PLLModel.Ts = TS_OBSERVE;

	//pre-filter参数初始化
    PreFilterId.Ts = PLLModel.Ts;
    PreFilterId.wp = 300.0f;
    PreFilterIq.Ts = PLLModel.Ts;
    PreFilterIq.wp = 300.0f;

    prefilter_test_d.Ts = PLLModel.Ts;
    prefilter_test_d.wp = 300.0f;
    prefilter_test_q.Ts = PLLModel.Ts;
    prefilter_test_q.wp = 300.0f;

	//SMO参数初始化
	SMOModel.Ld = LD;
	SMOModel.Lq = 0.13f;//LQ;
	SMOModel.Rs = RS;
	SMOModel.Ts = PLLModel.Ts;

//	//扩展反电动势观测器参数
//	EMFModel.Ld = LD;
//	EMFModel.Lq = LQ;
//	EMFModel.R  = RS;
//	EMFModel.Ts = PLLModel.Ts;
//	EMFModel.Emf_PI_a.Kp = EmfKp;//1
//	EMFModel.Emf_PI_a.Ki = EmfKi; //29
//	EMFModel.Emf_PI_b.Kp = EmfKp;
//	EMFModel.Emf_PI_b.Ki = EmfKi;

//	//smo af反电动势观测器
//	smo_af.Lq = LQ;
//	smo_af.Rs = RS;
//	smo_af.Ts = PLLModel.Ts;

    //abe的基于有效磁链的观测器
	FluxModule.Ld = LD;
	FluxModule.Lq = LQ;
	FluxModule.Rs = RS;
	FluxModule.pm_flux = PHIF;
	FluxModule.SampleTime = PLLModel.Ts;
//	//abe的低通滤波器算法
//	LowPass.wc = 96.56;
//	LowPass.SampleTime = TS_OBSERVE;

//	AdaptiveModule.SampleTime = TS_OBSERVE;
//	AdaptiveModule.Ld = LD;
//	AdaptiveModule.Lq = LQ;
//	AdaptiveModule.Rs = RS;
//	AdaptiveModule.pm_flux = PHIF;
//	AdaptiveModule.wc = 79.1184;
//	AdaptiveModule.kpPLL = 21.2;
//	AdaptiveModule.kiPLL = 636.4;
//	AdaptiveModule.pll_wc = 20*PI;
//	AdaptiveModule.kPmflux = 5;


//    //TD性能测试
//	td_disc_iq.h = TS_OBSERVE;
//	td_disc_iq.h0 = TS_OBSERVE;
//	td_disc_iq.r0 = 800000;

//	td_cont_iq.h = TS_SAMPLE;
//	td_cont_iq.r = 1000000;

	/*------------参数测量模块初始化------------*/
    //高频信号注入法初始化
    //dq轴注入信号
    d_i_Ramp.Ts = Ts_o;
    d_i_Ramp.Slope = 39*BI_PI;
    d_i_Ramp.UpLimit = 300000*BI_PI;
    d_i_Ramp.LowLimit = 0;
    d_i_inject_amp = 0.4;

    q_i_Ramp.Ts = Ts_o;
    q_i_Ramp.Slope = 57*BI_PI;
    q_i_Ramp.UpLimit = 400000*BI_PI;
    q_i_Ramp.LowLimit = 0;
    q_i_inject_amp = 0.5;

	//apa初始化
    apa_pmsm.deta[0] = 0.05;
    apa_pmsm.deta[1] = 0.2;
    apa_pmsm.lambda = 1.2;
    apa_pmsm.mu = 1.5;
    apa_pmsm.init(&apa_pmsm);
    //激励信号提取模块初始化
    //采用带通滤波器提取激励信号
    d_u_bp.xi = 0.707;
    d_u_bp.omega = d_i_Ramp.Slope;
    d_u_bp.Ts = Ts_o;
    d_u_bp.init(&d_u_bp);

    q_u_bp.xi = 0.707;
    q_u_bp.omega = q_i_Ramp.Slope;
    q_u_bp.Ts = Ts_o;
    q_u_bp.init(&q_u_bp);

    d_i_bp.xi = 0.707;
    d_i_bp.omega = d_i_Ramp.Slope;
    d_i_bp.Ts = Ts_o;
    d_i_bp.init(&d_i_bp);

    q_i_bp.xi = 0.707;
    q_i_bp.omega = q_i_Ramp.Slope;
    q_i_bp.Ts = Ts_o;
    q_i_bp.init(&q_i_bp);

    //采用sogi提取激励信号初始化
    d_u_sogi.omega = d_i_Ramp.Slope;
    d_u_sogi.gain = 1;
    d_u_sogi.Ts = Ts_o;


    q_u_sogi.omega = q_i_Ramp.Slope;
    q_u_sogi.gain = 1;
    q_u_sogi.Ts = Ts_o;

    d_i_sogi.omega = d_i_Ramp.Slope;
    d_i_sogi.gain = 1;
    d_i_sogi.Ts = Ts_o;

    q_i_sogi.omega = q_i_Ramp.Slope;
    q_i_sogi.gain = 1;
    q_i_sogi.Ts = Ts_o;


#endif

	//测试IO初始化
	test_gpio_init();

	EINT;
	ERTM;

	// Start CPU-Timer
	CpuTimer0Regs.TCR.all = 0x4000;	// Enable CPU-Timer Interrupt and start CPU-timer immediately.
	CpuTimer1Regs.TCR.all = 0x4000; // Use write-only instruction to set TSS bit = 0

#if	BUILDLEVEL==BUILDLEVEL0
//	sample_cali_2();
#endif
	zero_drift_cali(); //零漂校正函数

	while(1)
	{
	    asm("          NOP");
	}

}

/*========================================
 * 代码结构说明：
 * timer0中断服务函数：观测代码，包括电流采样、速度采样、无传感器控制
 * timer1中断服务函数：控制代码，包括速度环，电流控制器，开关状态控制
 *
 * ======================================*/
/**
 * @brief CPU定时器0中断服务函数
 * @time
 * */

int StartEnable  = 0;
Uint16 WaveIndex = 6;
float SpeedRef   = 300;
float IdRef      =-1;///-2.0f;//
float IqRef      =  3.0f;


float EmfAmp;
float ThetaErr = 0;
float SpeedEst = 0;
float SpeedErr = 0;
//float ForwardVoltUd = 0;
//float ForwardVoltUq = 0;
float TransCoef =  30/NP/PI;
float RealWe;

float Ld_est;
float Lq_est;
float Ld_est2;
float Lq_est2;
float Ld_est3;
float Lq_est3;
////由初始数据得到的拟合值
//float coef1 = 0.2903856974225287f;
//float coef2 =-0.0360236954854691f;
//float coef3 = 0.002639246848755355f;//2.639246848755355e-03
//float coef4 = -0.00008790790105904f;//-8.790790105904035e-05
//float coef5 = 0;
////由样本数据得到的拟合值,该拟合值与group 20修正很接近
//float coef1 = 0.250909391649172f;
//float coef2 =-0.00480021842560034f;
//float coef3 =-0.00499422201786249f;
//float coef4 = 0.000499635993792678f;
//float coef5 = 0;
////由group1 20修正得到的拟合值
//float coef1 = 0.24904318141876f;
//float coef2 =-0.00203220679337257f;
//float coef3 = -0.00641633861331588f;
//float coef4 = 0.000785661599311858f;
//float coef5 =-0.0000194216555268243f;
////由group1 10修正得到的拟合值
//float coef1 = 0.223127825193385f;
//float coef2 = 0.0266359332906783f;
//float coef3 =-0.0189411560684f;
//float coef4 = 0.00310588945646714f;
//float coef5 =-0.000172020352120689f;
//由group1 0修正得到的拟合值
float coef1 = 0.197216304660467f;
float coef2 = 0.0552975665975915f;
float coef3 =-0.0314632448483111f;
float coef4 = 0.00542543706285997f;
float coef5 =-0.00032455700074393f;

float Ld_coef[4] = {0.0634766132171779f,-0.0251262967346384f,0.00568693053902587f,-0.000419560457983289};

float iq_abs[4]; //0~2分别是电流绝对值，平方，三次方 四次方

long int ContorlCount = 0;
long int CountTime = 0;
Uint16 ParamEnable = 0;
float  theta_err_comp = 0;
inline float float_abs(float in)
{
	if(in>0)
		return in;
	else
		return -in;
}
float theta_ele_control_point = 0;
Uint16 CloseFlag = 0;
Uint16 Lq_select = 3;
float id_last = 0;
float iq_last = 0;
float id_slope = 0;
float iq_slope = 0;
interrupt void cpu_timer0_isr(void)
{

//	GpioDataRegs.GPBDAT.bit.GPIO58 = 1;

	//转子信息采样
	QEPModel.calc(&QEPModel);
	//模拟信号采样
	AnalogSampAccModel.data_proce(&AnalogSampAccModel);
	AnalogSampAccModel.read(&AnalogSampAccModel);

	//clark变换
	CurrClarkModel.As = AnalogSampAccModel.MeasVal[ia_e];
	CurrClarkModel.Bs = AnalogSampAccModel.MeasVal[ib_e];
	CurrClarkModel.cal(&CurrClarkModel);

	//park变换
	CurrParkModel.Alpha = CurrClarkModel.Alpha;
	CurrParkModel.Beta  = CurrClarkModel.Beta;
	if(CloseFlag == 1)
		CurrParkModel.Angle = PLLModel.Theta_est;
	else
		CurrParkModel.Angle = QEPModel.theta_elec;
	CurrParkModel.cal(&CurrParkModel);

	//电流反馈滤波，消除高频干扰，但会降低系统的带宽
	lp_id.u = CurrParkModel.Ds;
	lp_id.cal(&lp_id);
	lp_iq.u = CurrParkModel.Qs;
	lp_iq.cal(&lp_iq);


/*==================主体算法=======================*/
	if(TimeStamp++%2==0)  //观测算法分频
	{
		observe_control();
	}
	else
	{
	    //电感计算
		GpioDataRegs.GPBDAT.bit.GPIO58 = 1;
	    motor_param_cal();
		if(TimeStamp2++%2==0)
		{
			basic_control();
		}
		GpioDataRegs.GPBDAT.bit.GPIO58 = 0;
	}

//    //设置控制计时
//	if(StartEnable!=1)
//	{
//		ContorlCount = TimeStamp2;
//	}
//	else
//	{
//		CountTime = TimeStamp2-ContorlCount;
//		if(CountTime<100000)// 40000/5000=8
//		{
//			SpeedRef = 300;
//		}
//		else if(CountTime<180000UL)
//		{
//			SpeedRef = 500;
//		}
//		else if(CountTime<260000UL)
//		{
//			SpeedRef = 300;
//		}
//		else if(CountTime<360000UL)
//		{
//			SpeedRef = 0;
//		}
//		else
//		{
//			StartEnable = 0;
//		}
//	}




/*==================数据观察部分====================*/
	if(frame_5.SendIndex == 0)
	{
		if(WaveIndex ==0)
		{
			frame_5.data1 = (s16)((AnalogSampAccModel.MeasVal[ia_e])*1000.0f);
			frame_5.data2 = (s16)((AnalogSampAccModel.MeasVal[ib_e])*1000.0f);
//			frame_5.data3 = (s16)(IparkTest.Alpha );
			frame_5.data3 = (s16)((AnalogSampAccModel.MeasVal[uab_e])*10.0f);
			frame_5.data4 = (s16)(QEPModel.SpeedRpm * 10);
		}
		else if(WaveIndex ==1)
		{
//			frame_5.data1 = (s16)(td_continuous.v1*1000.0f);
//			frame_5.data2 = (s16)(td_discrete.v1  *1000.0f);
			frame_5.data1 = (s16)(lp_id.y*1000.0f);
			frame_5.data2 = (s16)(lp_iq.y*1000.0f);
//			frame_5.data3 = (s16)(Ld_est*1000.0f);//lp_d.y*1000.0f
//			frame_5.data4 = (s16)(Lq_est*1000.0f);//lp_q.y*1000.0f
//			frame_5.data3 = (s16)(CurRegModel.idRef*1000.0f);
//			frame_5.data4 = (s16)(CurRegModel.iqRef*1000.0f);
			frame_5.data3 = (s16)(VoltPark.Qs*100);
			frame_5.data4 = (s16)(QEPModel.SpeedRpm * 10);
//			frame_5.data3 = (s16)(IdRef * 1000.0f);
//			frame_5.data4 = (s16)(SpeedLoop.Out*1000.0f);
		}
		else if(WaveIndex==2)
		{
//			frame_5.data1 = (s16)(VoltIparkModel.Ds*100.0f);
//			frame_5.data2 = (s16)(VoltIparkModel.Qs*100.0f);
//			frame_5.data1 = (s16)(CurRegModel.Outd*100.0f);
//			frame_5.data2 = (s16)(CurRegModel.Outq*100.0f);
//			frame_5.data3 = (s16)(CurRegModel.idFdb*1000.0f);
//			frame_5.data4 = (s16)(CurRegModel.iqFdb*1000.0f);
//			frame_5.data1 = (s16)(td_discrete.v1  *1000);
//			frame_5.data2 = (s16)(td_discrete.v2  *10);
//			frame_5.data3 = (s16)(td_continuous.v1*1000);//ForwardVoltUd
//			frame_5.data4 = (s16)(td_continuous.v2*10);//ForwardVoltUq
			frame_5.data1 = (s16)(lp_id.y*1000.0f);
			frame_5.data2 = (s16)(lp_iq.y*1000.0f);
			frame_5.data3 = (s16)(CurrParkModel.Ds*1000.0f);
			frame_5.data4 = (s16)(CurrParkModel.Qs*1000.0f);
//			frame_5.data3 = (s16)(ForVoltModule.Esm*10);
//			frame_5.data4 = (s16)(ForVoltModule.Est*10);
		}
		else if(WaveIndex ==3)
		{
//			frame_5.data1 = (s16)(SMOModel.i_alpha*1000);
//			frame_5.data2 = (s16)(SMOModel.ie_alpha *1000);
//			frame_5.data3 = (s16)(SMOModel.i_beta *1000);//ForwardVoltUd
//			frame_5.data4 = (s16)(SMOModel.ie_beta *1000);//ForwardVoltUq
//			frame_5.data1 = (s16)(CurrParkModel.Qs*1000.0f);
//			frame_5.data2 = (s16)(td_continuous.v1*1000.0f);
//			frame_5.data2 = (s16)(AnalogSampAccModel.MeasVal[uab_e]*10.0f);
//			frame_5.data3 = (s16)(AnalogSampAccModel.MeasVal[ia_e] *1000.0f);//ForwardVoltUd
//			frame_5.data4 = (s16)(AnalogSampAccModel.MeasVal[ib_e] *1000.0f);//ForwardVoltUq
			frame_5.data1 = (s16)(VoltPark.Ds *100.0f);
			frame_5.data2 = (s16)(VoltPark.Qs *100.0f);
			frame_5.data3 = (s16)(lp_id.y*1000.0f);
			frame_5.data4 = (s16)(lp_iq.y*1000.0f);
		}
//		else if(WaveIndex==4)  //对比反电动势相位与实际相位的差别
//		{
//			frame_5.data1 = (s16)(CurRegModel.id_pout*100.0f);
//			frame_5.data2 = (s16)(CurRegModel.id_iout*100.0f);
//			frame_5.data3 = (s16)(CurRegModel.iq_pout*100.0f);
//			frame_5.data4 = (s16)(CurRegModel.iq_iout*100.0f);
//		}
//		else if(WaveIndex==5) //滤波器输入输出对比
//		{
//			frame_5.data1 = (s16)(PLLModel.We_est*TransCoef*10.0f);
//			frame_5.data2 = (s16)(ThetaErr   *1000.0f);
//			frame_5.data3 = (s16)(PreFilterIq.input*1000.0f);
//			frame_5.data4 = (s16)(PreFilterIq.output*1000.0f);
//		}
		else if(WaveIndex==4)  //对比反电动势相位与实际相位的差别
		{
//			frame_5.data1 = (s16)(prefilter_test_d.output*1000.0f);
//			frame_5.data2 = (s16)(prefilter_test_q.output*1000.0f);
//			frame_5.data3 = (s16)(ThetaErr*1000.0f);
//			frame_5.data4 = (s16)(CurRegModel.iqFdb*100.0f);
			frame_5.data1 = (s16)(VoltPark.Ds *100.0f);
			frame_5.data2 = (s16)(VoltPark.Qs *100.0f);
			frame_5.data3 = (s16)(lp_id.y*1000.0f);
			frame_5.data4 = (s16)(QEPModel.theta_elec*1000.0f);
		}
		else if(WaveIndex==5) //滤波器输入输出对比
		{
//			frame_5.data1 = (s16)(prefilter_test_d.output*1000.0f);
//			frame_5.data2 = (s16)(prefilter_test_q.output*1000.0f);
//			frame_5.data3 = (s16)(PreFilterId.output*1000.0f);
//            frame_5.data4 = (s16)(PreFilterIq.output *1000.0f);
			frame_5.data1 = (s16)(d_i_amp*1000.0f);
			frame_5.data2 = (s16)(q_i_amp*1000.0f);
			frame_5.data3 = (s16)(d_u_amp*1000.0f);
            frame_5.data4 = (s16)(q_u_amp*1000.0f);

//			frame_5.data3 = (s16)(ThetaErr*1000.0f);
//			frame_5.data4 = (s16)(CurrParkModel.Qs*100.0f);
		}
		else if(WaveIndex==6)
		{
//			frame_5.data1 = (s16)(apa_pmsm.deta[0] *1000.0f);
//			frame_5.data2 = (s16)(apa_pmsm.deta[1] *1000.0f);
			frame_5.data1 = (s16)(Ld_est3 *1000.0f);
			frame_5.data2 = (s16)(Lq_est3 *1000.0f);
			frame_5.data3 = (s16)(lp_id.y *1000.0f);
			frame_5.data4 = (s16)(lp_iq.y *1000.0f);
		}
		else if(WaveIndex==7) //最终结果对比
		{
			frame_5.data1 = (s16)(lp_iq.y*1000.0f);//lp_iq.y
//			frame_5.data1 = (s16)(CurrParkModel.Qs*1000.0f);//lp_iq.y
//			frame_5.data2 = (s16)(lp_we_est.y*TransCoef*10.0f);
			frame_5.data2 = (s16)(Ld_est2*1000.0f);
			frame_5.data3 = (s16)(ThetaErr   *1000.0f);
			frame_5.data4 = (s16)(Lq_est2*1000.0f);
//			frame_5.data4 = (s16)(QEPModel.SpeedRpm*10.0f);
//			frame_5.data1 = (s16)(AdaptiveModule.pll_speed *10.0f);
//			frame_5.data2 = (s16)(AdaptiveModule.position * 1000.0f);
//			frame_5.data3 = (s16)(AdaptiveModule.Aflux_mag *100.0f);
//			frame_5.data4 = (s16)(ThetaErr*1000.0f);
		}
		else if(WaveIndex==8) //无速度保存数据
		{
			frame_5.data1 = (s16)(ThetaErr*1000.0f);
			frame_5.data2 = (s16)(SpeedErr*100.0f);
			frame_5.data3 = (s16)(lp_id.y*1000.0f);
			frame_5.data4 = (s16)(lp_iq.y*1000.0f);
		}
		else if(WaveIndex==9) //无速度保存数据 滤波器对比
		{
			frame_5.data1 = (s16)(ThetaErr*1000.0f);
			frame_5.data2 = (s16)(SpeedErr*100.0f);
			frame_5.data3 = (s16)(PreFilterId.output*1000.0f); //lp_emf_d.y
			frame_5.data4 = (s16)(PreFilterIq.output*1000.0f); //lp_emf_q.y
//			frame_5.data3 = (s16)(lp_emf_d.y*1000.0f); //
//			frame_5.data4 = (s16)(lp_emf_q.y*1000.0f); //
		}
		else if(WaveIndex==10) //无速度保存数据 收敛性对比
		{
			frame_5.data1 = (s16)(ThetaErr*1000.0f);
			frame_5.data2 = (s16)(SpeedErr*100.0f);
			frame_5.data3 = (s16)(SpeedEst*10.0f);
			frame_5.data4 = (s16)(PLLModel.Input*1000.0f);
		}
	}
	frame_5.send_wave(&frame_5);

//	GpioDataRegs.GPBDAT.bit.GPIO58 = 0;

	// Acknowledge this interrupt to receive more interrupts from group 1
    PieCtrlRegs.PIEACK.all = PIEACK_GROUP1;
}
/**
 * @brief:电机观测器算法
 *
 * */
float gain_1 = 0.5;
float gain_2 = 0.5;
void observe_control(void)
{
	float * p_Dst;
	unsigned i;
    if(StartEnable==1)
    {
        // 电压重构
    	VoltResModel.Vdc_Meas = AnalogSampAccModel.MeasVal[udc_e];
    	VoltResModel.MfuncV1 = (float)(PWMModel.MyEpwmPeriod - EPwm1Regs.CMPA.half.CMPA) / PWMModel.MyEpwmPeriod - 0.002f;// - 0.002f
    	if(VoltResModel.MfuncV1 < 0)
    		VoltResModel.MfuncV1 = 0;
    	VoltResModel.MfuncV2 = (float)(PWMModel.MyEpwmPeriod - EPwm2Regs.CMPA.half.CMPA) / PWMModel.MyEpwmPeriod - 0.002f;//- 0.002f
    	if(VoltResModel.MfuncV2< 0)
    	    VoltResModel.MfuncV2 = 0;
    	VoltResModel.MfuncV3 = (float)(PWMModel.MyEpwmPeriod - EPwm3Regs.CMPA.half.CMPA) / PWMModel.MyEpwmPeriod- 0.002f;//- 0.002f
        if(VoltResModel.MfuncV3< 0)
        	VoltResModel.MfuncV3 = 0;
		VoltResModel.calc(&VoltResModel);


		RealWe = QEPModel.SpeedRpm *NP*PI/30;

		VoltPark.Alpha = VoltResModel.Valpha;
		VoltPark.Beta  = VoltResModel.Vbeta;
		VoltPark.Angle = QEPModel.theta_elec;
		VoltPark.cal(&VoltPark);

//		//考虑逆变器非线性
//		IparkTest.Ds = VoltPark.Ds;
//		IparkTest.Qs = VoltPark.Qs - 0.922997f;
//		IparkTest.Angle = QEPModel.theta_elec;
//		IparkTest.calc(&IparkTest);
//		VoltResModel.Valpha = IparkTest.Alpha;
//		VoltResModel.Vbeta  = IparkTest.Beta;


        SMOModel.Ld = Ld_est;// Ld_est;   apa_pmsm.deta[0]
        SMOModel.Lq = Lq_est;// Lq_est;  Lq_est2 apa_pmsm.deta[1]
		SMOModel.i_alpha = CurrClarkModel.Alpha;
		SMOModel.i_beta  = CurrClarkModel.Beta;
		SMOModel.u_alpha = VoltResModel.Valpha;
		SMOModel.u_beta  = VoltResModel.Vbeta;
		SMOModel.we      = RealWe; //PLLModel.We_est RealWe
		SMOModel.cal(&SMOModel);
		EmfAmp = sqrtf(SMOModel.e_alpha*SMOModel.e_alpha + SMOModel.e_beta*SMOModel.e_beta) + 0.0000001f;
		ParkEmf.Alpha = SMOModel.e_alpha/EmfAmp;
		ParkEmf.Beta  = SMOModel.e_beta /EmfAmp;
		ParkEmf.Angle = PLLModel.Theta_est;
		ParkEmf.cal(&ParkEmf);


		//预滤波(上面三类观测器均使用该预滤波器)
		PreFilterId.we    = PLLModel.We_est; //PLLModel.We_est RealWe
		PreFilterId.input = ParkEmf.Ds;
		PreFilterId.cal(&PreFilterId);
		PreFilterIq.we    = PLLModel.We_est; //PLLModel.We_est  RealWe
		PreFilterIq.input = ParkEmf.Qs;
		PreFilterIq.cal(&PreFilterIq);
		lp_emf_q.u = ParkEmf.Qs;
		lp_emf_q.cal(&lp_emf_q);
		lp_emf_d.u = ParkEmf.Ds;
		lp_emf_d.cal(&lp_emf_d);
		//测试代码，验证反电动势观测器观测相位是否准确(上面三类观测器共用该变量)
//		ParkEmfTest.Alpha = ParkEmf.Alpha;
//		ParkEmfTest.Beta  = ParkEmf.Beta;
//		ParkEmfTest.Angle = QEPModel.theta_elec+PI/2;//
//		ParkEmfTest.cal(&ParkEmfTest);
//		prefilter_test_q.input = ParkEmfTest.Qs;
//		prefilter_test_q.we    = RealWe;
//		prefilter_test_q.cal(&prefilter_test_q);
//		prefilter_test_d.input = ParkEmfTest.Ds;
//		prefilter_test_d.we    = RealWe;
//		prefilter_test_d.cal(&prefilter_test_d);

//	    FluxModule.Lq = Lq_est;
//	    FluxModule.Lq =  Ld_est;
//		FluxModule.Gain1 = 20+gain_1*float_abs(FluxModule.speed);
//		FluxModule.position = PLLModel.Theta_est;
//		FluxModule.speed = PLLModel.We_est;
//		FluxModule.vgama = VoltResModel.Valpha;
//        FluxModule.vsigma = VoltResModel.Vbeta;
//        FluxModule.igama  = CurrClarkModel.Alpha;
//        FluxModule.isigma = CurrClarkModel.Beta;
//        FluxModule.Gain2 = gain_2 * FluxModule.speed;
//		FluxModule.cal(&FluxModule);

        //对比1 滤波器比较  目的:谐波对比
//		PLLModel.Input = lp_emf_q.y; //PreFilterIq.output
		//对比2 sin(deta) 与deta的比较，目的：收敛性对比
//		theta_err_comp = PreFilterIq.output; //
		theta_err_comp = atan(PreFilterIq.output/PreFilterId.output); //
		PLLModel.Input = theta_err_comp;
//		//abe算法
//		PLLModel.Input = atan2f(FluxModule.SigmaFlux,FluxModule.GamaFlux);
		PLLModel.cal(&PLLModel);


		lp_we_est.u = PLLModel.We_est;
		lp_we_est.cal(&lp_we_est);


		//速度误差
		SpeedEst = lp_we_est.y * TransCoef;
		SpeedErr = QEPModel.SpeedRpm - SpeedEst;

		//转速误差
		//abe观测器算法 不需要添加PI/2
//		ThetaErr =  QEPModel.theta_elec - AdaptiveModule.position;

		//传统观测器需要添加PI/2
		if(PreFilterId.output>=0)
			ThetaErr =  QEPModel.theta_elec - PLLModel.Theta_est + PI/2 ;//
		else
			ThetaErr =  QEPModel.theta_elec - PLLModel.Theta_est + PI*3/2;//
        //显示出来
		if(ThetaErr>PI)
			ThetaErr =ThetaErr - BI_PI;
		else if(ThetaErr<-PI)
			ThetaErr = ThetaErr + BI_PI;

		if(float_abs(ThetaErr)>1.0)
			CloseFlag = 0;
    }
    else
    {
    	VoltResModel.MfuncV1 = 0;
    	VoltResModel.MfuncV2 = 0;
    	VoltResModel.MfuncV3 = 0;

    	SpeedLoop.i_out = 0;

    	CurRegModel.id_iout = 0;
    	CurRegModel.iq_iout = 0;

    	SMOModel.ie_alpha = 0;
    	SMOModel.ie_beta  = 0;

    	p_Dst = (float*)(&PreFilterId);
    	for(i = 0;i<9;i++)
    		*(p_Dst+i) = 0;
    	p_Dst = (float*)(&PreFilterIq);
    	for(i = 0;i<9;i++)
    		*(p_Dst+i) = 0;

    	PLLModel.LF.IntVal = 0;
    	PLLModel.Theta_est = 0;

    	FluxModule.GamaState = 0;
    	FluxModule.SigmaState = 0;
    }
}
/**
 * @brief: 电机参数计算
 *
 * */
float LqUpper = 1.2;
float LqLower = -1.2;
void motor_param_cal(void)
{
    //由group1 0修正得到的拟合值
	if(Lq_select == 0)
	{
		coef1 = 0.2903856974225287f;
		coef2 =-0.0360236954854691f;
		coef3 = 0.002639246848755355f;//2.639246848755355e-03
		coef4 = -0.00008790790105904f;//-8.790790105904035e-05
		coef5 = 0;
	}
//	else if(Lq_select == 1)
//	{
//		coef1 = 0.250909391649172f;
//		coef2 =-0.00480021842560034f;
//		coef3 =-0.00499422201786249f;
//		coef4 = 0.000499635993792678f;
//		coef5 = 0;
//	}
//	else if(Lq_select == 2)
//	{
//		coef1 = 0.25110206904907f;
//		coef2 =-0.00430949782713999f;
//		coef3 =-0.00588432681914851f;
//		coef4 = 0.000778534668199991;
//		coef5 =-0.0000244535095450236f;
//	}
	else if(Lq_select == 3)
	{
		coef1 = 0.223127825193385f;
		coef2 = 0.0266359332906783f;
		coef3 =-0.0189411560684f;
		coef4 = 0.00310588945646714f;
		coef5 =-0.000172020352120689f;
	}
//	else if(Lq_select == 4)
//	{
//		coef1 = 0.197216304660467f;
//		coef2 = 0.0552975665975915f;
//		coef3 =-0.0314632448483111f;
//		coef4 = 0.00542543706285997f;
//		coef5 =-0.00032455700074393f;
//	}

	//动态电感值计算
	iq_abs[0] =float_abs(lp_iq.y);//float_abs(CurrParkModel.Qs)   float_abs(lp_iq.y)
	if(iq_abs[0]>0.3f)
	{
		iq_abs[1] = iq_abs[0]*iq_abs[0];
		iq_abs[2] = iq_abs[1]*iq_abs[0];
		iq_abs[3] = iq_abs[2]*iq_abs[0];
		Lq_est = coef1 + coef2*iq_abs[0] + coef3*iq_abs[1] + coef4*iq_abs[2] + coef5*iq_abs[3];
		if(Lq_est>LQ)
			Lq_est = LQ;
		Ld_est = Ld_coef[0] + Ld_coef[1]*iq_abs[0] + Ld_coef[2]*iq_abs[1] + Ld_coef[3]*iq_abs[2];
		if(Ld_est>LD)
			Ld_est = LD;
		else if(Ld_est<0.04)
			Ld_est = 0.04;

	}

//	//电感计算
//    if(RealWe>10)
//	{
//		if(iq_abs[0]>0.01f)
//		{
//			Lq_est2 = -(VoltPark.Ds - RS*lp_id.y)/(RealWe*lp_iq.y);
//			if(Lq_est2>1.5f)
//				Lq_est2 = 1.5f;
//			else if(Lq_est2<-1.5f)
//				Lq_est2 = -1.5f;
//
//			if(IdRef!=0)
//    			Ld_est2  =((VoltPark.Qs - RS*lp_iq.y)/RealWe-PHIF)/lp_id.y;
//			if(Ld_est2>LD)
//                Ld_est2 = LD;
//			else if(Ld_est2<0.02)
//				Ld_est2 = 0.02;
//		}
//	}
//    else if(RealWe>12)
//	{
//		if(iq_abs[0]>0.3f)
//		{
//			Lq_est2 = -(VoltPark.Ds - RS*lp_id.y)/(RealWe*lp_iq.y);
//			if(Lq_est2>1.5f)
//				Lq_est2 = 1.5f;
//			else if(Lq_est2<0.0005f)
//				Lq_est2 = 0.0005f;
//
//			if(IdRef!=0)
//    			Ld_est2  =((VoltPark.Qs - RS*lp_iq.y)/RealWe-PHIF)/lp_id.y;
//			if(Ld_est2>LD)
//                Ld_est2 = LD;
//			else if(Ld_est2<0.02)
//				Ld_est2 = 0.02;
//		}
//		else
//		{
//			if(lp_iq.y>=-0.3)
//				Lq_est2 = 2.2;
//			else
//                Lq_est2 = 0.005;
//		}
//	}

//	id_slope = lp_id.y - lp_id.y_last;
//	iq_slope = lp_iq.y - lp_iq.y_last;
//	apa_pmsm.y[0] = Ts_o*(VoltPark.Ds - RS*CurrParkModel.Ds);
//	apa_pmsm.y[1] = Ts_o*(VoltPark.Qs - RS*CurrParkModel.Qs - RealWe*PHIF);
//	apa_pmsm.x_t[0][0] = id_slope;
//	apa_pmsm.x_t[0][1] = -Ts_o*RealWe*CurrParkModel.Qs;
//	apa_pmsm.x_t[1][0] = Ts_o*RealWe*CurrParkModel.Ds;
//	apa_pmsm.x_t[1][1] = iq_slope;
//	apa_pmsm.cal(&apa_pmsm);

    //信号注入法计算电感
    d_i_Ramp.cal(&d_i_Ramp);
    q_i_Ramp.cal(&q_i_Ramp);
    d_i_inject = d_i_inject_amp*sinf(d_i_Ramp.Output);
    q_i_inject = q_i_inject_amp*sinf(q_i_Ramp.Output);
	//高频电压提取
	d_u_bp.u = VoltPark.Ds;//id_ori;
	d_u_bp.cal(&d_u_bp);
	q_u_bp.u = VoltPark.Qs;//iq_ori;
	q_u_bp.cal(&q_u_bp);
	//高频电流提取
	d_i_bp.u = CurrParkModel.Ds;
	d_i_bp.cal(&d_i_bp);
	q_i_bp.u = CurrParkModel.Qs;
	q_i_bp.cal(&q_i_bp);
	//sogi构建alpha beta相
	//电压构建
	d_u_sogi.signal = d_u_bp.y;
	d_u_sogi.cal(&d_u_sogi);
	d_u_amp = sqrtf(d_u_sogi.alpha*d_u_sogi.alpha+d_u_sogi.beta*d_u_sogi.beta);
	q_u_sogi.signal = q_u_bp.y;
	q_u_sogi.cal(&q_u_sogi);
	q_u_amp = sqrtf(q_u_sogi.alpha*q_u_sogi.alpha+q_u_sogi.beta*q_u_sogi.beta);
	//电流构建
	d_i_sogi.signal = d_i_bp.y;
	d_i_sogi.cal(&d_i_sogi);
	d_i_amp = sqrtf(d_i_sogi.alpha*d_i_sogi.alpha+d_i_sogi.beta*d_i_sogi.beta);
	q_i_sogi.signal = q_i_bp.y;
	q_i_sogi.cal(&q_i_sogi);
	q_i_amp = sqrtf(q_i_sogi.alpha*q_i_sogi.alpha+q_i_sogi.beta*q_i_sogi.beta);
    Ld_est3 = d_u_amp / (d_i_Ramp.Slope*d_i_amp);
    Lq_est3 = q_u_amp / (q_i_Ramp.Slope*q_i_amp);

}
/**
 * @brief:电机基本控制算法
 *
 */
float MtpaId,MtpaIq,MtpaTmp1;
Uint16 OperationM = 0;
void basic_control(void)
{
//	GpioDataRegs.GPBDAT.bit.GPIO58 = 1;
	if(StartEnable==1)
	{
		SpeedLoopCount=(SpeedLoopCount+1)%SpeedLoopPrescaler;
		if(SpeedLoopCount==0)
		{
			//速度闭环
			SpeedLoop.Ref = SpeedRef;
			if (CloseFlag == 1)
				SpeedLoop.Fdb = lp_we_est.y *TransCoef;
			else
				SpeedLoop.Fdb = QEPModel.SpeedRpm;
			SpeedLoop.cal(&SpeedLoop);
		}
//	    MtpaTmp1 = acosf( (-PHIF+sqrtf(PHIF*PHIF+8*(LD-Lq_est)*(LD-Lq_est)*SpeedLoop.Out*SpeedLoop.Out))\
//	                    /(4*(LD-Lq_est)*SpeedLoop.Out));
//	    MtpaId = cosf(MtpaTmp1)*SpeedLoop.Out;
//	    MtpaIq = sinf(MtpaTmp1)*SpeedLoop.Out;

//		//前馈电压解耦控制
//		ForVoltModule.Id = IdRef;//lp_id.y;
//		ForVoltModule.Iq = SpeedLoop.Out;//lp_iq.y;
//		ForVoltModule.Ws = RealWe;
//		ForVoltModule.cal(&ForVoltModule);
//        //PI电流环
//		IdLoop.Ref = IdRef;
//		IdLoop.Fdb = lp_id.y;
//		IdLoop.cal(&IdLoop);
//		IqLoop.Ref = SpeedLoop.Out;
//		IqLoop.Fdb = lp_iq.y;
//		IqLoop.cal(&IqLoop);
//		VoltIparkModel.Ds = IdLoop.Out + ForVoltModule.Esm;
//		VoltIparkModel.Qs = IqLoop.Out + ForVoltModule.Est;
//		VoltIparkModel.Angle = QEPModel.theta_elec+RealWe*0.5*IqLoop.Ts;
//		VoltIparkModel.calc(&VoltIparkModel);

		//复矢量电流控制器

	    if(inject_enable != 1)
	    {
			CurRegModel.idRef = IdRef;//IdRef;//MtpaId;
		    CurRegModel.iqRef = SpeedLoop.Out;//SpeedLoop.Out;//IqRef MtpaIq;//
	    }
	    else
	    {
			CurRegModel.idRef = IdRef + d_i_inject ;//
		    CurRegModel.iqRef = SpeedLoop.Out + q_i_inject ;//
	    }
		CurRegModel.idFdb = lp_id.y;//lp_d.y CurrParkModel.Ds
		CurRegModel.iqFdb = lp_iq.y;// lp_q.y CurrParkModel.Qs
		CurRegModel.We = RealWe;
		CurRegModel.cal(&CurRegModel);
		//park反变换
		VoltIparkModel.Ds = CurRegModel.Outd;//CurRegModel.Outd lp_d.y
		VoltIparkModel.Qs = CurRegModel.Outq;//CurRegModel.Outq lp_q.y
		if(CloseFlag == 1)
			VoltIparkModel.Angle = PLLModel.Theta_est;
		else
			VoltIparkModel.Angle = QEPModel.theta_elec;
		VoltIparkModel.calc(&VoltIparkModel);

		//七段SVPWM调制
		SvgenModel.Ualpha = VoltIparkModel.Alpha;
		SvgenModel.Ubeta  = VoltIparkModel.Beta;
		SvgenModel.Udc    = AnalogSampAccModel.MeasVal[udc_e];
		SvgenModel.calc(&SvgenModel);

		//送入寄存器，输出PWM波形
		PWMModel.MfuncC1 = SvgenModel.Ta;
		PWMModel.MfuncC2 = SvgenModel.Tb;
		PWMModel.MfuncC3 = SvgenModel.Tc;
		PWMModel.update(&PWMModel);

		//使能PWM输出
		GpioDataRegs.GPADAT.bit.GPIO31 = 0;
	}
	else
	{
		//禁止PWM输出
		GpioDataRegs.GPADAT.bit.GPIO31 = 1;
	}
//	GpioDataRegs.GPBDAT.bit.GPIO58 = 0;
}




interrupt void cpu_timer1_isr(void)
{
	;
}

