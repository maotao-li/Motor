#include "ramp_cntl.h"

void ramp_calc(RampCntl_str * RampCntl_p)
{
	RampCntl_p->Output = RampCntl_p->Output + RampCntl_p->Slope * RampCntl_p->Ts;
	if(RampCntl_p->Output > RampCntl_p->UpLimit)
		RampCntl_p->Output = RampCntl_p->UpLimit;
	else if (RampCntl_p->Output < RampCntl_p->LowLimit)
		RampCntl_p->Output = RampCntl_p->LowLimit;
}

