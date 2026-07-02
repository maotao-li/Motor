/* =================================================================================
File name:       GATE2PWM.C  (IQ version)                   
Originator:		Train Control and Traction Driver Lab by Hou Liming&Cui Hengbin
//为配合占空比程序而编写的，不用占空比时用不到该函数
=====================================================================================*/
#include "gate2pwm.h"


/**
 * @brief 由电压矢量查询得到三个桥臂的状态
 * @note  该代码取自直接转矩控制
 * @time
 * */
void gate2pwm_calc(GATE2PWM *v)
{       
  float temp;
  temp = 1 - v->DUTY;
  switch (v->Gates)
  {
    case 0 : v->Ta = temp; v->Tb = temp; v->Tc = temp; break;
		case 1 : v->Ta = temp; v->Tb = temp; v->Tc = v->DUTY; break;
		case 2 : v->Ta = temp; v->Tb = v->DUTY; v->Tc = temp; break;
		case 3 : v->Ta = temp; v->Tb = v->DUTY; v->Tc = v->DUTY; break;
		case 4 : v->Ta = v->DUTY; v->Tb = temp; v->Tc = temp; break;
		case 5 : v->Ta = v->DUTY; v->Tb = temp; v->Tc = v->DUTY; break;
		case 6 : v->Ta = v->DUTY; v->Tb = v->DUTY; v->Tc = temp; break;
		case 7 : v->Ta = v->DUTY; v->Tb = v->DUTY; v->Tc = v->DUTY; break;
		default: break;
  }
}
//===========================================================================
// No more.
//===========================================================================




