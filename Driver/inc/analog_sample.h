/*
 * analog_sample.h
 *
 *  Created on: 2020年6月24日
 *      Author: SongtaoLi
 */

#ifndef DRIVER_INC_ANALOG_SAMPLE_H_
#define DRIVER_INC_ANALOG_SAMPLE_H_

#include "DSP2833x_Device.h"     // DSP2833x Headerfile Include File
#include "DSP2833x_Examples.h"   // DSP2833x Examples Include File
#include "DMA.h"


/*------------------------通用adc相关配置--------------------------------------------------
* @biref 1采样方式:通过PWM出发ADC采集并利用DMA输出传输，支持8个通道的数据采集
*        2采样设置：根据采样需求，对应修改枚举体的通道数；设置重复采样次数； 默认采样率为10KHz
* @note  该种采样方式会占用一定的CPU计算时间，酌情使用
----------------------------------------------------------------------------------------*/
typedef enum
{
	ia_e=0,
    ib_e,
    udc_e,
	uab_e,
	ubc_e,
	num_e,
}AdcChannel_e;
#define REPEAT_NUM 5 //一个控制周期内重复采样次数

extern volatile Uint16 ADCConvertedValue[REPEAT_NUM][num_e];
extern volatile Uint16 ADCCountNum;

// ADC start parameters
#define ADC_MODCLK 0x3 // HSPCLK = SYSCLKOUT/2*ADC_MODCLK2 = 150/(2*3)   = 25.0 MHz
#define ADC_CKPS   0x1   // ADC module clock = HSPCLK/2*ADC_CKPS   = 25.0MHz/(1*2) = 12.5MHz
#define ADC_SHCLK  0x7   // S/H width in ADC module periods                        = 8 ADC clocks

///*================================
// 采样值说明：
// MeasVal = ADCValue * SampKp + SampOffset
// * */
//typedef struct {
//				float MeasVal[num_e];   //adc采样计算结果
//				float ADCValue[num_e];  //处理后的ADC值(0~4095)
//				float SampKp[num_e];    //采样比例
//				float SampOffset[num_e];//采样偏移
//
//				float VoltSampFiltTime; //直流电压采样低通滤波时间常数
//				float VoltSampFiltLast; //上一次滤波后的直流采样ADC值
//
//				//adc 采样出发pwm设置
//			    Uint16 ADCPwmPeriod;
//			    Uint16 PosIndex; //最新采样位置
//
//				volatile Uint16 * MyUpdateCount;  // effect of the variable is ensuring information has been updata when it is used
//				volatile Uint16 (*DstAddr)[num_e];//直接将目标地址设置为二维数组指针，方便后面使用
//
//				void (*init)();
//				void (*data_proce)();
//				void (*read)();
//			   }AnalogSample_str;         //information get struct
//
// #define ANALOG_SAMPLE_DEFAULTS { \
//									{0,0,0,0,0},\
//									{0,0,0,0,0},\
//									{0,0,0,0,0},\
//									{0,0,0,0,0},\
//									0,0,\
//									0,\
//									0,\
//									&ADCCountNum,\
//									ADCConvertedValue,\
//									(void (*)()) analog_samp_init,\
//									(void (*)()) analog_samp_data_proc,\
//									(void (*)()) analog_samp_read\
//                                }
//void analog_samp_init(AnalogSample_str *);
//void analog_samp_data_proc(AnalogSample_str *);
//void analog_samp_read(AnalogSample_str *);
//void analog_samp_init2(AnalogSample_str *p);



/*-----------------------------------------------------------------------------
定向的adc相关配置
注意:只能采4个通道，采样率由触发pwm周期决定，默认采样率为10KHz
-----------------------------------------------------------------------------*/
typedef struct {
				float MeasVal[4];   //adc采样计算结果
				float ADCValue[4];  //处理后的ADC值(0~4095)
				float SampKp[4];    //采样比例
				float SampOffset[4];//采样偏移

                Uint16 ChSelect;     // Parameter: ADC channel selection

				//adc 采样出发pwm设置
			    Uint16 ADCPwmPeriod; //决定采样率

				float VoltSampFiltTime; //直流电压采样低通滤波时间常数
				float VoltSampFiltLast; //上一次滤波后的直流采样ADC值

                void (*init)();       // Pointer to the init function
                void (*data_proce)();
                void (*read)();       // Pointer to the read function
               } AnalogSampAcc_str;

#define ANALOG_SAMP_ACC_DEFAULTS { 0,0,0,0,\
								   0,0,0,0,\
								   0,0,0,0,\
								   0,0,0,0,\
								   0x2165,\
								   100,\
								   0,0,\
								  (void (*)())adc_acc_init, \
								  (void (*)())adc_acc_data_proc3, \
								  (void (*)())adc_acc_read\
								 }

void adc_acc_init(AnalogSampAcc_str *p);
void adc_acc_data_proc(AnalogSampAcc_str *p);
void adc_acc_read(AnalogSampAcc_str *p);
void adc_acc_data_proc2(AnalogSampAcc_str *p);
void adc_acc_data_proc3(AnalogSampAcc_str *p);




#endif /* DRIVER_INC_ANALOG_SAMPLE_H_ */
