/*
 * AdaptiveModel.h
 *
 *  Created on: 2021Äê1ÔÂ21ÈÕ
 *      Author: SongtaoLi
 */

#ifndef USER_INC_ADAPTIVEMODEL_H_
#define USER_INC_ADAPTIVEMODEL_H_
#ifndef PI
#define PI  3.141592653589793
#endif
#include <math.h>

typedef struct{
	float vgama;
	float vsigma;

	float igama;
	float isigma;

	float speed;
    float position;

	float GamaFlux;
    float GamaState;

	float SigmaFlux;
    float SigmaState;

	float Gain1;
	float Gain2;

    float Rs;
    float Ld;
    float Lq;
    float pm_flux;

    float SampleTime;
    float ErrorGama;
    float ErroRsigma;
    // PLL_Gains
    float kpPLL;
    float kiPLL;
    float pll_Integral;
    float pll_wc;
    float pll_speed;
    // Rs Component
    float kpRs;
    float kiRs;
    float Rs_Integral;

    float Aflux_mag;
    float pm_flux_integral;
    float kPmflux;
    float GamaFluxLPF;
    float SigmaFluxLPF;
    float wc;


    void (*cal)();
}Adaptive_Model;
void Activeupdate2(Adaptive_Model* F);
#define Default_Active2 {\
						0, 0, 0, 0, 0, 0, \
						0, 0.715, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,\
						0, 0, 0, 0, 0,\
						0, 0, 0, \
						0, 0, 0, \
						0.715, 0, 0,\
						(void (*)())Activeupdate2,\
}



#endif /* USER_INC_ADAPTIVEMODEL_H_ */
