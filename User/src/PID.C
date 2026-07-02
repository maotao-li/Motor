#include "PID.h"


void pid_param_set(pid_str *Str,float p, float i,float d,float out_max,float out_min,float int_max,float int_min)
{
    Str->Kp = p;
	Str->Ki = i;
	Str->Kd = d;
	Str->OutMax = out_max;
	Str->OutMin = out_min;
    Str->IntegUpper = int_max;
    Str->IntegLower = int_min;
}

void pid_cal(pid_str * Str)
{
    Str->Error[NOW] = Str->Ref - Str->Fdb;
	Str->p_out = Str->Kp * Str->Error[NOW];

	Str->i_out = Str->i_out + Str->Ki*Str->Error[NOW]*Str->Ts;
	if(Str->i_out > Str->IntegUpper)
		Str->i_out = Str->IntegUpper;
	if(Str->i_out < Str->IntegLower)
		Str->i_out = Str->IntegLower;

	Str->d_out = Str->Kd * (Str->Error[NOW] - Str->Error[LAST]);

	Str->Error[LAST] = Str->Error[NOW];

	Str->Out = Str->p_out + Str->i_out + Str->d_out;
	if(Str->Out > Str->OutMax)
		Str->Out = Str->OutMax;
	else if(Str->Out < Str->OutMin)
		Str->Out = Str->OutMin;
}
/**
 * @brief: 动态积分钳位PI控制器
 *
 * */
void pid_cal2(pid_str *Str)
{
	float temp_up,temp_low;

    Str->Error[NOW] = Str->Ref - Str->Fdb;
	Str->p_out = Str->Kp * Str->Error[NOW];

	//动态积分钳位值计算
	temp_up = Str->OutMax - Str->p_out;
	if(temp_up>=0)
		Str->IntegUpper = temp_up;
	temp_low = Str->OutMin - Str->p_out;
	if(temp_low<=0)
		Str->IntegLower = temp_low;

	Str->i_out = Str->i_out + Str->Ki*Str->Error[NOW]*Str->Ts;
	if(Str->i_out > Str->IntegUpper)
		Str->i_out = Str->IntegUpper;
	if(Str->i_out < Str->IntegLower)
		Str->i_out = Str->IntegLower;

	Str->d_out = Str->Kd * (Str->Error[NOW] - Str->Error[LAST]);

	Str->Error[LAST] = Str->Error[NOW];

	Str->Out = Str->p_out + Str->i_out + Str->d_out;
	if(Str->Out > Str->OutMax)
		Str->Out = Str->OutMax;
	else if(Str->Out < Str->OutMin)
		Str->Out = Str->OutMin;
}

