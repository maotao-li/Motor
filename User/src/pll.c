#include "pll.h"
#include "param.h"
///**
//  * @brief DPLL函数
//	* @time  2019.8.23
//	* @note  未测试
//	         此处环路滤波器的输入值为反电动势Q轴分量，直接由外部输入
//*/
//void DPLL_cal(DPLL_str * Str)
//{
//	Str->LF_1.err = Str->Input ;
//	Str->LF_1.IntVal = Str->LF_1.IntVal + Str->LF_1.err*Str->LF_1.Ki*Str->Ts;
//	Str->LF_1.Out = Str->LF_1.Kp*Str->LF_1.err + Str->LF_1.IntVal;
//
//	Str->We_est = Str->LF_1.Out;
//	Str->Theta1 = Str->Theta1 + Str->LF_1.Out*Str->Ts;
//
//	Str->LF_2.err = Str->Theta1 - Str->Theta2;
//	Str->LF_2.IntVal = Str->LF_2.IntVal + Str->LF_2.err*Str->LF_2.Ki*Str->Ts;
//	Str->LF_2.Out = Str->LF_2.Kp*Str->LF_2.err + Str->LF_2.IntVal;
//
//	Str->Theta2 = Str->Theta2 + Str->LF_2.Out*Str->Ts;
//
//	Str->Theta_est = Str->Theta1 + Str->LF_2.err;
//}

/**
  * @brief PLL函数
	* @time  2019.8.23
	* @note  未测试
           此处PLL环路滤波器的输入值为反电动势Q轴分量，直接由外部输入
*/
void PLL_cal(PLL_str * Str)
{
	Str->LF.err = Str->Input ;
	Str->LF.IntVal = Str->LF.IntVal + Str->LF.Ki*Str->LF.err*Str->Ts;
	Str->LF.Out = Str->LF.Kp*Str->LF.err +Str->LF.IntVal;
	
	Str->We_est = Str->LF.Out;
	Str->Theta_est = Str->Theta_est + Str->LF.Out*Str->Ts;

	if(Str->Theta_est >BI_PI)
		Str->Theta_est = Str->Theta_est - BI_PI;
	else if(Str->Theta_est < 0)
		Str->Theta_est = Str->Theta_est + BI_PI;

}
