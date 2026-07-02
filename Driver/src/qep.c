/*
 * qep.c
 *
 *  Created on: 2019年11月23日
 *      Author: SongtaoLi
 */

#include "qep.h"

/*======================QEP GPIO 初始化===========================*/
void POSSPEED_Init(POSSPEED *p)
{
	InitEQep1Gpio();

	EQep1Regs.QUPRD=1500000;			// Unit Timer for 100Hz at 150 MHz SYSCLKOUT

	EQep1Regs.QDECCTL.bit.QSRC=00;		// QEP quadrature count mode

	EQep1Regs.QDECCTL.bit.QAP = 0;      //根据实际添加  这里已经反相

	EQep1Regs.QEPCTL.bit.FREE_SOFT=2;
	EQep1Regs.QEPCTL.bit.PCRM=00;		// PCRM=00 mode - QPOSCNT reset on index event
	EQep1Regs.QEPCTL.bit.UTE=1; 		// Unit Timeout Enable
	EQep1Regs.QEPCTL.bit.QCLM=1; 		// Latch on unit time out
	EQep1Regs.QPOSMAX=p->LineEncoder*4-1;
	EQep1Regs.QEPCTL.bit.QPEN=1; 		// QEP enable

	EQep1Regs.QCAPCTL.bit.UPPS=0;   	// 1/32 for unit position
	EQep1Regs.QCAPCTL.bit.CCPS=6;		// 1/128 for CAP clock
	EQep1Regs.QCAPCTL.bit.CEN=1; 		// QEP Capture Enable
}

/**
 * @brief 位置速度计算函数
 * @note  由TI提供代码修改得到
 * @time
 * */
float SpeedOld = 0;
void POSSPEED_Calc(POSSPEED *p)
{
     long unsigned int pos32bval;

//**** Position calculation - mechanical and electrical motor angle  ****//
//     p->DirectionQep = EQep1Regs.QEPSTS.bit.QDF;    // Motor direction: 0=CCW/reverse, 1=CW/forward

	 pos32bval = EQep1Regs.QPOSCNT;     // capture position once per QA/QB period

	 p->theta_raw = pos32bval+ p->cal_angle;        // raw theta = current pos. + ang. offset from QA
	 if(p->theta_raw > p->MaxPosCount)
		 p->theta_raw = p->theta_raw - p->MaxPosCount;
	 else if(p->theta_raw < 0)
		 p->theta_raw = p->theta_raw + p->MaxPosCount;

	 // The following lines calculate p->theta_mech
	 p->theta_mech = p->theta_raw * BI_PI / (p->MaxPosCount);

	 // The following lines calculate p->elec_mech
     p->theta_elec = p->pole_pairs*p->theta_mech;  //
     if(p->theta_elec>BI_PI)
    	 p->theta_elec = p->theta_elec - BI_PI;
     else if(p->theta_elec<0)
    	 p->theta_elec = p->theta_elec + BI_PI;


     // Check an index occurrence
     if (EQep1Regs.QFLG.bit.IEL == 1)
     {
    	p->index_sync_flag = 0x00F0;
    	EQep1Regs.QCLR.bit.IEL=1;					// Clear interrupt flag
     }


//**** High Speed Calculation using QEP Position counter ****//
// Check unit Time out-event for speed calculation:
// Unit Timer is configured for 100Hz in INIT function

	if(p->index_sync_flag ==0x00F0)
	{
		if(p->SpeedCount == p->CalPrescaler)
		{
			p->Num_fr = pos32bval - p->oldpos;
			if (p->Num_fr > p->MaxPosCount/2 )
				p->Num_fr =  p->Num_fr - p->MaxPosCount;    // x2-x1 should be negative
			else if (p->Num_fr < -(p->MaxPosCount/2) )
				p->Num_fr = p->MaxPosCount + p->Num_fr;    // x2-x1 should be negative

			// Change motor speed from pu value to rpm value
			p->SpeedRpm_fr = p->Scaler_fr *  p->Num_fr;

			p->SpeedCount = 1;

			// Update the electrical angle
			p->oldpos = pos32bval;
		}
		else
			p->SpeedCount++;


//	//**** Low-speed computation using QEP capture counter ****//
//		if(EQep1Regs.QEPSTS.bit.UPEVNT==1)                 // Unit position event
//		{
//			if(EQep1Regs.QEPSTS.bit.COEF==0)               // No Capture overflow
//			{
//				p->Num_pr = EQep1Regs.QCPRDLAT;   // temp1 = t2-t1
//				if(CapOverFlag>0)
//				CapOverFlag = CapOverFlag -1;
//			}
//			else							               // Capture overflow, saturate the result
//			{
//				p->Num_pr = 0xFFFF;
//				CapOverFlag = 2;
//			}
//
//			// Convert p->Speed_pr to RPM
//			if (p->DirectionQep==0)                                 // Reverse direction = negative
//				p->SpeedRpm_pr = - p->Scaler_pr/p->Num_pr; 	//
//			else                                                    // Forward direction = positive
//				p->SpeedRpm_pr =   p->Scaler_pr/p->Num_pr;
//			EQep1Regs.QEPSTS.all=0x88;					// Clear Unit position event flag
//														// Clear overflow error flag
//		}
//		if(CapOverFlag>0)
//			p->SpeedRpm_pr = 0;


//		if((p->SpeedRpm_fr - SpeedOld )> 300 || (SpeedOld - p->SpeedRpm_fr)< -300)
//			p->SpeedRpm_fr = SpeedOld;
//		SpeedOld = p->SpeedRpm_fr;

		p->SpeedRpm = p->SpeedRpm_fr * p->FilterT + p->SpeedRpm*(1 - p->FilterT);
	}
}





//===========================================================================
// End of file.
//===========================================================================

