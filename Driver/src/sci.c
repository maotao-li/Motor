/*
 * sci.c
 *
 *  Created on: 2019年10月20日
 *      Author: SongtaoLi
 */

#include "sci.h"

/*=============SCI_B配置=======================*/

/**
 * @brief sci IO端口配置
 * @note  初始化IO 包括sci_B接收发送端口配与 大周平台所设计的485芯片控制IO
 */
void gpio_scib_init()
{
	EALLOW;

	//SCIB通信引脚
    GpioCtrlRegs.GPAPUD.bit.GPIO18 = 0;	   // Enable pull-up for GPIO18 (SCITXDB)

    GpioCtrlRegs.GPAPUD.bit.GPIO19 = 0;	   // Enable pull-up for GPIO19 (SCIRXDB)

    GpioCtrlRegs.GPAQSEL2.bit.GPIO19 = 3;  // Asynch input GPIO19 (SCIRXDB)

    GpioCtrlRegs.GPAMUX2.bit.GPIO18 = 2;   // Configure GPIO18 for SCITXDB operation

    GpioCtrlRegs.GPAMUX2.bit.GPIO19 = 2;   // Configure GPIO19 for SCIRXDB operation

    //485芯片控制IO
    //接收端控制 低电平有效
    GpioCtrlRegs.GPCMUX2.bit.GPIO80 = 0;
    GpioCtrlRegs.GPCPUD.bit.GPIO80 = 0;
    GpioCtrlRegs.GPCDIR.bit.GPIO80 = 1;


    //发送端控制 高电平有效
    GpioCtrlRegs.GPBMUX1.bit.GPIO47 = 0;
    GpioCtrlRegs.GPBPUD.bit.GPIO47 = 0;
    GpioCtrlRegs.GPBDIR.bit.GPIO47 = 1;

    EDIS;

    GpioDataRegs.GPBDAT.bit.GPIO47 = 1;
    GpioDataRegs.GPCDAT.bit.GPIO80 = 0;
}

/**
 * @brief 初始化SCI_B   FIFO
 * @note
 **/
void scib_fifo_init()
{
    ScibRegs.SCIFFTX.all=0xE040;
    ScibRegs.SCIFFRX.all=0x204f;
    ScibRegs.SCIFFCT.all=0x0;
}

/**
 * @brief SCI_B 模式配置
 * @note 此函数是将SCI_B配置回环模式，用于测试
 **/
void scib_loopback_init(SCI_str * SciB)
{
	unsigned int BaudReg;
 	ScibRegs.SCICCR.all =0x0007;   // 1 stop bit,  No loopback
                                   // No parity,8 char bits,
                                   // async mode, idle-line protocol
	ScibRegs.SCICTL1.all =0x0003;  // enable TX, RX, internal SCICLK,
                                   // Disable RX ERR, SLEEP, TXWAKE
	ScibRegs.SCICTL2.all =0x0003;
	ScibRegs.SCICTL2.bit.TXINTENA =1;
	ScibRegs.SCICTL2.bit.RXBKINTENA =1;
#if (CPU_FRQ_150MHZ)
      BaudReg = 37500000/8/(SciB->Baud)-1;
      ScibRegs.SCIHBAUD    =(BaudReg&0xff00)>>8;  // 9600 baud @LSPCLK = 37.5MHz.
      ScibRegs.SCILBAUD    = BaudReg&0x00ff;
#endif
#if (CPU_FRQ_100MHZ)
      BaudReg = 25000000/8/(SciB->Baud)-1
      ScibRegs.SCIHBAUD    =(BaudReg&0xff00)>>8;  // 9600 baud @LSPCLK = 37.5MHz.
      ScibRegs.SCILBAUD    = BaudReg&0x00ff;
#endif
	ScibRegs.SCICCR.bit.LOOPBKENA =1; // Enable loop back
	ScibRegs.SCICTL1.all =0x0023;     // Relinquish SCI from Reset
}

/**
 * @brief SCI_B 模式配置
 * @note 此函数是将SCI_B配置空总线模式，正常使用该种模式
 **/
void scib_echoback_init(SCI_str * SciB)
{
	unsigned int BaudReg =0;
    // Note: Clocks were turned on to the SCIA peripheral
    // in the InitSysCtrl() function
	ScibRegs.SCICTL1.all =0x0023;  // Relinquish SCI from Reset

 	ScibRegs.SCICCR.all =0x0007;   // 1 stop bit,  No loopback
                                   // No parity,8 char bits,
                                   // async mode, idle-line protocol
	ScibRegs.SCICTL1.all =0x0003;  // enable TX, RX, internal SCICLK,
                                   // Disable RX ERR, SLEEP, TXWAKE
	ScibRegs.SCICTL2.all =0x0003;
	ScibRegs.SCICTL2.bit.TXINTENA =1;
	ScibRegs.SCICTL2.bit.RXBKINTENA =1;
	#if (CPU_FRQ_150MHZ)
	      BaudReg = 4687500/SciB->Baud -1;  //4687500 = 37.5Mhz/8
	      ScibRegs.SCIHBAUD    =(BaudReg&0xff00)>>8;  // 9600 baud @LSPCLK = 37.5MHz.
	      ScibRegs.SCILBAUD    = BaudReg&0x00ff;
	#endif
	#if (CPU_FRQ_100MHZ)
	      BaudReg = 25000000/8/(SciB->Baud)-1
	      ScibRegs.SCIHBAUD    =(BaudReg&0xff00)>>8;  // 9600 baud @LSPCLK = 37.5MHz.
	      ScibRegs.SCILBAUD    = BaudReg&0x00ff;
	#endif
	ScibRegs.SCICTL1.all =0x0023;  // Relinquish SCI from Reset
}

/**
 * @brief SCI_B 单位字节发送函数
 * @note
 **/
void scib_xmit( int data)
{
    while (ScibRegs.SCIFFTX.bit.TXFFST != 0) {}
    ScibRegs.SCITXBUF = data;
}


/*=================SCI_C配置========================*/

/**
 * @brief sci IO端口配置
 * @note  初始化IO 包括sci_C接收发送端口配与 大周平台所设计的485芯片控制IO
 */
void gpio_scic_init()
{
	EALLOW;

	//SCI_C通信引脚
    GpioCtrlRegs.GPBPUD.bit.GPIO63 = 0;	   // Enable pull-up for GPIO63 (SCITXDC)

    GpioCtrlRegs.GPBPUD.bit.GPIO62 = 0;	   // Enable pull-up for GPIO62 (SCIRXDC)

    GpioCtrlRegs.GPBQSEL2.bit.GPIO62 = 3;  // Asynch input GPIO19 (SCIRXDC)

    GpioCtrlRegs.GPBMUX2.bit.GPIO62 = 1;   // Configure GPIO62 to SCIRXDC

    GpioCtrlRegs.GPBMUX2.bit.GPIO63 = 1;   // Configure GPIO63 to SCITXDC

    //485芯片控制IO
    //接收端控制 低电平有效
    GpioCtrlRegs.GPBMUX1.bit.GPIO44 = 0;
    GpioCtrlRegs.GPBPUD.bit.GPIO44= 0;
    GpioCtrlRegs.GPBDIR.bit.GPIO44 = 1;


    //发送端控制 高电平有效
    GpioCtrlRegs.GPBMUX1.bit.GPIO43 = 0;
    GpioCtrlRegs.GPBPUD.bit.GPIO43 = 0;
    GpioCtrlRegs.GPBDIR.bit.GPIO43 = 0;

    EDIS;

    GpioDataRegs.GPBDAT.bit.GPIO43 = 0;
    GpioDataRegs.GPBDAT.bit.GPIO44 = 1;
}

/**
 * @brief 初始化SCI_C   FIFO
 * @note
 **/
void scic_fifo_init()
{
    ScicRegs.SCIFFTX.all=0xE040;
    ScicRegs.SCIFFRX.all=0x204f;
    ScicRegs.SCIFFCT.all=0x0;
}

/**
 * @brief SCI_C 模式配置
 * @note 此函数是将SCI_C配置空总线模式，正常使用该种模式
 **/
void scic_echoback_init(SCI_str * SciB)
{
	unsigned int BaudReg =0;
    // Note: Clocks were turned on to the SCIA peripheral
    // in the InitSysCtrl() function
	ScicRegs.SCICTL1.all =0x0023;  // Relinquish SCI from Reset

 	ScicRegs.SCICCR.all =0x0007;   // 1 stop bit,  No loopback
                                   // No parity,8 char bits,
                                   // async mode, idle-line protocol
	ScicRegs.SCICTL1.all =0x0003;  // enable TX, RX, internal SCICLK,
                                   // Disable RX ERR, SLEEP, TXWAKE
	ScicRegs.SCICTL2.all =0x0003;
	ScicRegs.SCICTL2.bit.TXINTENA =1;
	ScicRegs.SCICTL2.bit.RXBKINTENA =1;
	#if (CPU_FRQ_150MHZ)
	      BaudReg = 4687500/SciB->Baud -1;  //4687500 = 37.5Mhz/8
	      ScicRegs.SCIHBAUD    =(BaudReg&0xff00)>>8;  // 9600 baud @LSPCLK = 37.5MHz.
	      ScicRegs.SCILBAUD    = BaudReg&0x00ff;
	#endif
	#if (CPU_FRQ_100MHZ)
	      BaudReg = 25000000/8/(SciB->Baud)-1
	      ScicRegs.SCIHBAUD    =(BaudReg&0xff00)>>8;  // 9600 baud @LSPCLK = 37.5MHz.
	      ScicRegs.SCILBAUD    = BaudReg&0x00ff;
	#endif
	ScicRegs.SCICTL1.all =0x0023;  // Relinquish SCI from Reset
}

/**
 * @brief SCI_C 单位字节发送函数
 * @note
 **/
void scic_xmit( int data)
{
    while (ScicRegs.SCIFFTX.bit.TXFFST != 0) {}
    ScicRegs.SCITXBUF = data;
}


