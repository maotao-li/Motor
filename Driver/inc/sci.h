/*
 * sci.h
 *
 *  Created on: 2019Äê10ÔÂ20ÈÕ
 *      Author: SongtaoLi
 */

#ifndef __SCI_H__
#define __SCI_H__

#include "DSP2833x_Device.h"     // DSP2833x Headerfile Include File
#include "DSP2833x_Examples.h"   // DSP2833x Examples Include File
typedef struct {

	unsigned long Baud;
	void (*gpio_init)();
	void (*fifo_init)();
	void (*model_init)();
}SCI_str;

#define SCI_B_DEFAULTS {\
                        9600,\
                        (void (*)())gpio_scib_init,\
                        (void (*)())scib_fifo_init,\
						(void (*)())scib_echoback_init\
                       }

#define SCI_C_DEFAULTS {\
                        9600,\
                        (void (*)())gpio_scic_init,\
                        (void (*)())scic_fifo_init,\
						(void (*)())scic_echoback_init\
                       }

void gpio_scib_init(void);
void scib_fifo_init(void);
void scib_loopback_init(SCI_str *);
void scib_echoback_init(SCI_str *);
void scib_xmit(int  data);

void gpio_scic_init(void);
void scic_fifo_init(void);
void scic_echoback_init(SCI_str *);
void scic_xmit(int  data);

#endif



