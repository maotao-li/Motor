/*
 * filters.h
 *
 *  Created on: 2020��11��24��
 *      Author: SongtaoLi
 */

#ifndef USER_INC_FILTERS_H_
#define USER_INC_FILTERS_H_


#ifndef PI
  #define PI 3.14159265358f
#endif

/*==========================================
�?��滤波器�?用表达式:
(as+b)
------     不同系数值对应不同的滤波�?下面的T代表时间常数=1/w
(cs+1)
低�?滤波器：      高�?滤波�?
     1                      T*s
  -------                ---------
   T*s+1                   T*s+1
==========================================*/
/*-----------低�?滤波�?-------------*/
typedef struct{
	          //设置参数
			 float omega;
			 float Ts;
			  //中间系数
			 float a,b;
			  //历史�?
			 float y_last;
			  //输入输出
			 float u;
			 float y;
	          //初始化函数，用于计算中间系数
			  void (*init)();
			  //
			  void (*cal)();
             }first_order_lowpass_back_euler_str;
void first_order_lowpass_back_euler_init(first_order_lowpass_back_euler_str * v);
void first_order_lowpass_back_euler_cal(first_order_lowpass_back_euler_str * v);

#define FIR_ODE_LP_BE_DEFAULTS {\
                                0,0,\
								0,0,\
								0,\
	                            0,0,\
								(void (*)())first_order_lowpass_back_euler_init,\
								(void(*)())first_order_lowpass_back_euler_cal,\
                               }
///*-----------高�?滤波�?-------------*/
//typedef struct{
//	          //设置参数
//			 float omega;
//			 float Ts;
//			  //中间系数
//			 float a;
//			  //历史�?
//			 float u_last;
//			 float y_last;
//			  //输入输出
//			 float u;
//			 float y;
//	          //初始化函数，用于计算中间系数
//			  void(*init)();
//			  //
//			  void(*cal)();
//             }first_order_highpass_back_euler_str;
//void first_order_highpass_back_euler_init(first_order_highpass_back_euler_str * v);
//void first_order_highpass_back_euler_cal(first_order_highpass_back_euler_str * v);
//
//#define FIR_ODE_HP_BE_DEFAULTS {\
//                                0,0,\
//								0,0,\
//								0,\
//	                            0,0,\
//								(void(*)())first_order_highpass_back_euler_init,\
//								(void(*)())first_order_highpass_back_euler_cal,\
//                               }
//
//
///*==========================================
//二阶滤波器�?用表达式:
//(as^2 + bs+ c)
//-------------     不同系数值对应不同的滤波�?
//(s^2 + es+ f)
//低�?滤波器：          高�?滤波�?            带�?滤波�?             带阻滤波器：
//        ω^2                   s^2                    2ξωs                   s^2+ω^2
//------------------    -----------------      -------------------      ------------------
//(s^2 + 2ξωs + ω^2)    (s^2 + 2ξωs + ω^2)     (s^2 + 2ξωs + ω^2)       (s^2 + 2ξωs + ω^2)
//==========================================*/
///*-----------低�?滤波�?-------------*/
//typedef struct{
//	           //设置参数
//	          float omega;
//			  float xi;
//			  float Ts;
//			   //中间系数
//			  float y_k1,y_k2;
//			  float u_k,u_k1;//u_k2与u_k值一�?
//			   //历史�?
//			  float u_last,u_llast;
//			  float y_last,y_llast;
//	           //输入输出
//			  float u;
//			  float y;
//			   //初始化函数，用于计算中间系数
//			   void(*init)();
//			   //
//			   void(*cal)();
//              }second_order_lowpass_tusrin_str;
//void second_order_lowpass_tusrin_init(second_order_lowpass_tusrin_str * v);
//void second_order_lowpass_tusrin_cal(second_order_lowpass_tusrin_str * v);
//#define SEC_ODE_LP_TUS_DEFAULTS {\
//	                             0,0,0,\
//	                             0,0,0,0,\
//								 0,0,0,0,\
//								 0,0,\
//								 (void(*)())second_order_lowpass_tusrin_init,\
//								 (void(*)())second_order_lowpass_tusrin_cal,\
//                                }
///*-----------高�?滤波�?-------------*/
//typedef struct{
//	           //设置参数
//	          float omega;
//			  float xi;
//			  float Ts;
//			   //中间系数
//			  float u_k,u_k1;//u_k2 等于u_k
//			  float y_k1,y_k2;
//			   //历史�?
//			  float u_last,u_llast;
//			  float y_last,y_llast;
//	           //输入输出
//			  float u;
//			  float y;
//			   //初始化函数，用于计算中间系数
//			   void(*init)();
//			   //
//			   void(*cal)();
//              }second_order_highpass_tusrin_str;
//void second_order_highpass_tusrin_init(second_order_highpass_tusrin_str *v);
//void second_order_highpass_tusrin_cal(second_order_highpass_tusrin_str *v);
//
//#define SEC_ODE_HP_TUS_DEFAULTS {\
//	                             0,0,0,0,\
//	                             0,0,0,\
//								 0,0,0,0,\
//								 0,0,\
//								 (void(*)())second_order_highpass_tusrin_init,\
//								 (void(*)())second_order_highpass_tusrin_cal,\
//                                }
/*-----------带�?滤波�?-------------*/
typedef struct{
	           //设置参数
	          float omega;
			  float xi;
			  float Ts;
			   //中间系数
			  float u_k;//u_k1�?，u_k2=u_k1
			  float y_k1,y_k2;
			   //历史�?
			  float u_last,u_llast;
			  float y_last,y_llast;
	           //输入输出
			  float u;
			  float y;
			   //初始化函数，用于计算中间系数
			   void(*init)();
			   //
			   void(*cal)();
              }second_order_bandpass_tusrin_str;
void second_order_bandpass_tusrin_init(second_order_bandpass_tusrin_str *v);
void second_order_bandpass_tusrin_cal(second_order_bandpass_tusrin_str *v);

#define SEC_ODE_BP_TUS_DEFAULTS {\
	                             0,0,0,\
	                             0,0,0,\
								 0,0,0,0,\
								 0,0,\
								 (void (*)())second_order_bandpass_tusrin_init,\
								 (void (*)())second_order_bandpass_tusrin_cal,\
                                }
//
///*-----------带阻滤波�?-------------*/
//typedef struct{
//	           //设置参数
//	          float omega;
//			  float xi;
//			  float Ts;
//			   //中间系数
//			  float u_k,u_k1;//u_k2 = u_k
//			  float y_k1,y_k2;
//			   //历史�?
//			  float u_last,u_llast;
//			  float y_last,y_llast;
//	           //输入输出
//			  float u;
//			  float y;
//			   //初始化函数，用于计算中间系数
//			   void (*init)();
//			   //
//			   void (*cal)();
//              }second_order_bandstop_tusrin_str;
//void second_order_bandstop_tusrin_init(second_order_bandstop_tusrin_str *v);
//void second_order_bandstop_tusrin_cal(second_order_bandstop_tusrin_str *v);
//
//#define SEC_ODE_BS_TUS_DEFAULTS {\
//	                             0,0,0,\
//	                             0,0,0,0,\
//								 0,0,0,0,\
//								 0,0,\
//								 (void(*)())second_order_bandstop_tusrin_init,\
//								 (void(*)())second_order_bandstop_tusrin_cal,\
//                                }

#endif /* USER_INC_FILTERS_H_ */
