#include "ANO_DT.h"


///**
//  * @brief 匿名科技数据帧发送函数
//  * @note  包含三个有效数据
//  * @time  2017.4.16
//  */
//void sendwave_tri(frame_1_t * frame)
//{
//	u8 len=10,sum=0;
//	u8 *data=(u8*)frame;
//	while(len--)
//	{
//		sum+=(*data);
//		frame->send_byte(*(data++));
//		data++;
//	}
//	frame->send_byte(sum);
//}
//
//
///**
//  * @brief 分段发送函数
//  * @note  主要用于解决高中断频率由于发送整个数据包时间太长导致的溢出
//                    代码有严格的逻辑顺序，不能随意变动
//
//                    现阶段代码中线发送数据量不能随意更改
//  * @time  2019.6.30
//  * @modifying time 2019.10.21
//  */
//void sendwave_tri_segm(frame_3_t * frame)
//{
//	u16 len=0; //用作发送计数
//	u16 data=0;
//	u16 *p_data=(u16*)frame + frame->SendIndex;
//	for(;len< frame->SendUnit;len++)
//	{
//		if(frame->SendIndex< 5)
//		{
//			//发送高8位
//			data = (*p_data&0xff00)>>8;
//			frame->send_byte(data);
//
//			//数据值累加，但只保留低8位
//			frame->SUM = (frame->SUM+data)&0x00ff;
//
//			//发送低8位
//			data = (*p_data)&0x00ff;
//			frame->send_byte(data);
//
//			//数据值累加，但只保留低8位
//			frame->SUM = (frame->SUM+data)&0x00ff;
//
//			//地址增加
//			p_data++;
//
//			//索引标记累加
//			frame->SendIndex++;
//		}
//		else    //前面一共发送了5个16位数据，最后发送校正位  此处发送SUM,并将分段发送标志清零
//		{
//			frame->send_byte(frame->SUM &0x00ff);
//			frame->SUM = 0;
//			frame->SendIndex = 0;
//			break;
//		}
//	}
//}
//
///**
//  * @brief 分段发送函数,用于dsp与单片机通信
//  * @note  主要用于解决高中断频率由于发送整个数据包时间太长导致的溢出
//                    代码有严格的逻辑顺序，不能随意变动
//
//                    现阶段代码中线发送数据量不能随意更改
//  * @time  2019.6.30
//  * @modifying time 2019.12.12
//  */
//void sendwave_dou_segm(frame_4_t * frame)
//{
////	u16 len=0; //用作发送计数
//	u16 data=0;
//	u16 *p_data=(u16*)frame + (frame->SendIndex >>1);
//
//	if(frame->SendIndex < FRAME_4_LENGH)
//	{
//		//修改后的发送机制 每20kHz下发送一个数据，减小405中断负担
//		if(frame->SendIndex%2==0)
//		{
//			//发送高8位
//			data = (*p_data&0xff00)>>8;
//			frame->send_byte(data);
//		}
//		else
//		{
//			//发送低8位
//			data = (*p_data)&0x00ff;
//			frame->send_byte(data);
//		}
//		//索引标记自增1
//		frame->SendIndex++;
//	}
//	if(frame->SendIndex >= FRAME_4_LENGH)
//	{
//		frame->SendIndex = 0;
//	}
//}

/**
  * @brief 分段发送函数2,用于dsp与单片机通信
  * @note  相比前1版本，增加帧尾校验位，解决通信出错造成的数据波动
                    代码有严格的逻辑顺序，不能随意变动

                    现阶段代码中线发送数据量不能随意更改
  * @time  2019.12.12
  * @modifying time 2020.12.9
  */
u16 CheckVarble = 0;
void sendwave_dou_segm2(frame_5_t * frame)
{
//	u16 len=0; //用作发送计数
	u16 data=0;
	u16 *p_data=(u16*)frame + (frame->SendIndex >>1);

	if(frame->SendIndex < FRAME_5_LENGH)
	{
		if(frame->SendIndex == 0)
		{
			//发送高8位 帧起始位
			data = (*p_data&0xff00)>>8;
			frame->send_byte(data);
			frame->SendIndex = frame->SendIndex+2;
		}
		else
		{
			//修改后的发送机制 每20kHz下发送一个数据，减小405中断负担
			if(frame->SendIndex%2==0)
			{
				//发送高8位
				data = (*p_data&0xff00)>>8;
				frame->send_byte(data);
			}
			else
			{
				//发送低8位
				data = (*p_data)&0x00ff;
				frame->send_byte(data);
			}
			//索引标记自增1
			frame->SendIndex++;
		}
	}
	else
	{
		CheckVarble = frame->data1+frame->data2+frame->data3+frame->data4;
		frame->send_byte((CheckVarble>>3)&0x00ff);
		frame->SendIndex = 0;
	}
}
s16 swap16bit(s16 value)  
{  
     return  (value<<8|((value&0xff00)>>8));
}  
