/**
 * 由于dsp28335地址编码格式为 一位地址位对应的是16位数据位，不同于arm系列一位地址为对应的8为数据位。
 * 为匹配上位机的数据帧格式，帧格式定义需适当调整。原u8数据类型全部调整为u16(两种数据占用的地址长度一致)
 * */


#ifndef _DATA_TRANSFER_H
#define	_DATA_TRANSFER_H

#include "sci.h"
#include "param.h"

///*==============三个16位数据发送结构体===================*/
//typedef struct
//{
//	u16 head;          //帧头，根据上位机固定为0xaaaa
//	u8  founction;     //功能位，根据上位机固定为0xf1
//	u8  Len;           //有效数据长度，该结构体中为0x06
//	s16 data1;
//	s16 data2;
//	s16 data3;
//	u8  SUM;
//	void (*swapbit)(); //16位数据交换函数，装载数据前必须调用该函数
//	void (*send_byte)(); //底层发送单位字节函数
//	void (*send_wave)(); //发送波形数据函数
//
//} frame_1_t;
//
//void sendwave_tri(frame_1_t * frame);
//
//#define FEAME_1_DEFAULTS {\
//	                      0xaaaa,\
//                          0xf1,\
//						  0x06,\
//						  0x0000,0x0000,0x0000,\
//						  0x00,\
//						  (void (*)())scib_xmit,\
//						  (void (*)())swap16bit,\
//						  (void (*)())sendwave_tri\
//                         }
//
///*==============三个16位数据分段发送结构体===================*/
//
//typedef struct
//{
//	u16 head;
//	u16 fcn_len; //功能码+数据长度
//	s16 data1;
//	s16 data2;
//	s16 data3;
//	u16  SUM;    //由u8调整为u16,但实际发送数据只发送低8位，保证与上位机匹配
//	//前面为固有数据成员，后部分为实现分段发送添加
//	u16  SendIndex;      //已经发送数据计数
//	u16  SendUnit;       //每次调用发送函数发送数据个数
//	int (*swapbit)(); //16位数据交换函数  在dsp中不调用该函数，在arm中装载数据前必须先调用该函数
//	void (*send_byte)(); //底层发送单位字节函数
//	void (*send_wave)(); //发送波形数据函数
//} frame_3_t;
//
//
//void sendwave_tri_segm(frame_3_t * frame);
//
//#define FEAME_3_DEFAULTS { \
//                          0xaaaa,\
//                          0xf106,\
//						  0x0000,0x0000,0x0000,\
//						  0x00,\
//						  0x00,\
//						  0x01,\
//						  (int (*)())swap16bit,\
//						  (void (*)())scib_xmit,\
//						  (void (*)())sendwave_tri_segm\
//                         }

////与单片机通信，自定义数据帧结构
//#define FRAME_4_LENGH    10     //frame_4 8byte有效数据长度
//typedef struct
//{
//	s16 data1;  //有效数据1
//	s16 data2;  //有效数据2
//	s16 data3;  //有效数据3
//	s16 data4;  //有效数据4
//	u16 tail;   //数据帧尾
//	//前面为固有数据成员，后部分为实现分段发送添加
//	u16  SendIndex;      //已经发送数据计数
//	u16  SendUnit;       //每次调用发送函数发送数据个数
//	void (*send_byte)(); //底层发送单位字节函数
//	void (*send_wave)(); //发送波形数据函数
//} frame_4_t;
//
//void sendwave_dou_segm(frame_4_t * frame);
//
//#define FEAME_4_DEFAULTS { \
//						  0x0000,0x0000,0x0000,0x0000,\
//						  0xaaaa,\
//			              0x00,0x01,\
//						  (void (*)())scic_xmit,\
//						  (void (*)())sendwave_dou_segm\
//                         }
//
//s16 swap16bit(s16 value);

//与单片机通信，自定义数据帧结构
#define FRAME_5_LENGH    10     //frame_5 8byte有效数据长度
typedef struct
{
	u16 tail;   //数据帧尾
	s16 data1;  //有效数据1
	s16 data2;  //有效数据2
	s16 data3;  //有效数据3
	s16 data4;  //有效数据4
	//前面为固有数据成员，后部分为实现分段发送添加
	u16  SendIndex;      //已经发送数据计数
	u16  SendUnit;       //每次调用发送函数发送数据个数
	void (*send_byte)(); //底层发送单位字节函数
	void (*send_wave)(); //发送波形数据函数
} frame_5_t;

void sendwave_dou_segm2(frame_5_t * frame);

#define FEAME_5_DEFAULTS { \
		                  0xaa00,\
						  0x0000,0x0000,0x0000,0x0000,\
			              0x00,0x01,\
						  (void (*)())scic_xmit,\
						  (void (*)())sendwave_dou_segm2\
                         }

s16 swap16bit(s16 value);

#endif


