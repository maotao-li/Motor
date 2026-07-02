#include "DMA.h"

interrupt void local_DINTCH1_ISR(void);
//volatile Uint16 ADC_ConvertedValue[ADC_DATA_NUMBER][ADC_CHANNEL];
//volatile int UpdateCount = 0;

void dma_ch1_init(volatile Uint16 *SrcAddr,volatile Uint16 *DstAddr,
		      Uint16 Bsize,
		      Uint16 Tsize,
			  Uint16 persel,Uint16 perinte, Uint16 datasize,Uint16 chinte
             )
{
	DMAInitialize();

	DMACH1AddrConfig(DstAddr,SrcAddr);
	DMACH1BurstConfig(Bsize,1,1);
	DMACH1TransferConfig(Tsize,-Bsize,1);
	DMACH1WrapConfig((Bsize+1)*(Tsize+1)-1,0,(Bsize+1)*(Tsize+1)-1,0);
	DMACH1ModeConfig(persel,perinte,ONESHOT_DISABLE,CONT_ENABLE,SYNC_DISABLE,SYNC_SRC,
	                 OVRFLOW_DISABLE,datasize,CHINT_END,CHINT_ENABLE);
	if(chinte==CHINT_ENABLE)
	{
        EALLOW;	// Allow access to EALLOW protected registers
		PieVectTable.DINTCH1= &local_DINTCH1_ISR;
		EDIS;   // Disable access to EALLOW protected registers

		IER |= M_INT7 ;
	}
	StartDMACH1();
}

interrupt void local_DINTCH1_ISR(void)     // DMA Channel 1
{
   PieCtrlRegs.PIEACK.all = PIEACK_GROUP7;
//   if( (UpdateCount++)>1000)
//	   UpdateCount = 1;
}




