#include "emf.h"
#include "math.h"

/**
  * @brief 永磁同步电机扩展反电动势计算
  * @nite 
	* @time 2019.8.22
 */
void emf_cal(EMF_str* Str)
{
	float u_temp_a = 0;
	float u_temp_b = 0;
	
	Str->Emf_PI_a.err = Str->i_alpha - Str->i_alpha_est;
	Str->Emf_PI_a.IntVal = Str->Emf_PI_a.IntVal + (Str->Emf_PI_a.err*Str->Emf_PI_a.Ki)*Str->Ts;
	Str->Emf_PI_a.Out = Str->Emf_PI_a.err*Str->Emf_PI_a.Kp + Str->Emf_PI_a.IntVal;
	
	Str->Emf_PI_b.err = Str->i_beta - Str->i_beta_est;
	Str->Emf_PI_b.IntVal = Str->Emf_PI_b.IntVal + (Str->Emf_PI_b.err*Str->Emf_PI_b.Ki)*Str->Ts;
	Str->Emf_PI_b.Out = Str->Emf_PI_b.err*Str->Emf_PI_b.Kp + Str->Emf_PI_b.IntVal;
	
	u_temp_a = Str->u_alpha - Str->i_beta*Str->we*(Str->Ld-Str->Lq);
	Str->i_alpha_est = Str->i_alpha_est + Str->Ts*((u_temp_a+Str->Emf_PI_a.Out-Str->R*Str->i_alpha_est) / Str->Ld);
	
	u_temp_b = Str->u_beta + Str->i_alpha*Str->we*(Str->Ld-Str->Lq);
	Str->i_beta_est = Str->i_beta_est + Str->Ts*((u_temp_b+Str->Emf_PI_b.Out - Str->R*Str->i_beta_est) / Str->Ld);	
	
	Str->Emf_alpha = -Str->Emf_PI_a.Out;
	Str->Emf_beta  = -Str->Emf_PI_b.Out;
}

