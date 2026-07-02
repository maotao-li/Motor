#ifndef __DMA_H__
#define __DMA_H__

#include "DSP2833x_Device.h"     // DSP2833x Headerfile Include File
#include "DSP2833x_Examples.h"   // DSP2833x Examples Include File


void dma_ch1_init(volatile Uint16 *SrcAddr,volatile Uint16 *DstAddr,
		      Uint16 Bsize,
		      Uint16 Tsize,
			  Uint16 persel,Uint16 perinte, Uint16 datasize,Uint16 chinte
             );


#endif

//end of file
