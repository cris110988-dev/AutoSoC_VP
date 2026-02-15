/* C-file used to test the CAN Peripheral. 
 * This implements a basic test, only in Basic mode.
 * First we test the various baudrates, then we go with the messages.
 * Improvements: extend the driver to PeliCAN mode, test the ACM and ACR thoroughly, play with registers.
 */

#define DEBUG 0
#define DBGFINE 0

//#define CLK_FREQ 100000000
//#include "../support/support.h"

#include "can_driver.h"

void buserr_except(){}
void dpf_except(){}
void ipf_except(){}
void lpint_except(){}
void align_except(){}
void illegal_except(){}
void hpint_except(){}
void dtlbmiss_except(){}
void itlbmiss_except(){}
void range_except(){}
void syscall_except(){}
void res1_except(){}
void trap_except(){}
void res2_except(){}

///////////////////////
// Self Test Program //
///////////////////////

int main()
{	
	// SelfTest Mode begins here
	CANPeripHandler can_handl;
	CANIRQHandler   irq_handl;
	TXMsgHandler     tx_handl;
	RXMsgHandler     rx_handl;

	int i;
	int loop_msg;
	int wait;
	uint8_t BRP;
	uint8_t TSEG1;
	uint8_t TSEG2;
	uint32_t timeout;

	uint8_t rx_buffer[8];
	
	// Peripheral Initalization and test
	// Registers testing
	volatile uint8_t modeReg;
	volatile uint8_t clkdivReg;
	volatile uint8_t errorReg;
	volatile uint8_t statusReg;
	volatile uint8_t irqGenReg;
	volatile uint8_t tim0Reg;
	volatile uint8_t tim1Reg;
	volatile uint8_t acrReg[8];
	volatile uint8_t acmReg[8];

	can_handl.CAN_Mode = 0x01;
	can_handl.LOM 	   = 0x01;
	can_handl.STM	   = 0x00;
	can_handl.AFM	   = 0x00;
	can_handl.CLKOff   = 0x00;
	can_handl.CD	   = 0x00;
	can_handl.ACR[0]   = 0x55;
	can_handl.ACR[1]   = 0x55;
	can_handl.ACR[2]   = 0x55;
	can_handl.ACR[3]   = 0x55;
	can_handl.ACM[0]   = 0x55;
	can_handl.ACM[1]   = 0x55;
	can_handl.ACM[2]   = 0x55;
	can_handl.ACM[3]   = 0x55;
	can_handl.B_TIM0   = 0x55;
	can_handl.B_TIM1   = 0x55;
	can_handl.EWL 	   = 0x55;
	canPeriphInit(&can_handl);
/*
	modeReg   = *(CAN_GNRAL_MODE_REG);
	clkdivReg = *(CAN_GNRAL_CLKDIV_REG);
	errorReg  = *(CAN_EXTND_EWLR_REG);
	tim0Reg   = *(CAN_GNRAL_TIM0_REG);
	tim1Reg   = *(CAN_GNRAL_TIM1_REG);
	acrReg[0] = *(CAN_EXTND_ACR0_REG);
	acrReg[1] = *(CAN_EXTND_ACR1_REG);
	acrReg[2] = *(CAN_EXTND_ACR2_REG);
	acrReg[3] = *(CAN_EXTND_ACR3_REG);
	acmReg[0] = *(CAN_EXTND_ACM0_REG);
	acmReg[1] = *(CAN_EXTND_ACM1_REG);
	acmReg[2] = *(CAN_EXTND_ACM2_REG);
	acmReg[3] = *(CAN_EXTND_ACM3_REG);
*/
	can_handl.CAN_Mode = 0x01;
	can_handl.LOM 	   = 0x00;
	can_handl.STM	   = 0x00;
	can_handl.AFM	   = 0x00;
	can_handl.CLKOff   = 0x00;
	can_handl.CD	   = 0x00;
	can_handl.ACR[0]   = 0xAA;
	can_handl.ACR[1]   = 0xAA;
	can_handl.ACR[2]   = 0xAA;
	can_handl.ACR[3]   = 0xAA;
	can_handl.ACM[0]   = 0xAA;
	can_handl.ACM[1]   = 0xAA;
	can_handl.ACM[2]   = 0xAA;
	can_handl.ACM[3]   = 0xAA;
	can_handl.B_TIM0   = 0xAA;
	can_handl.B_TIM1   = 0xAA;
	can_handl.EWL 	   = 0xAA;
	canPeriphInit(&can_handl);
/*
	modeReg   = *(CAN_GNRAL_MODE_REG);
	clkdivReg = *(CAN_GNRAL_CLKDIV_REG);
	errorReg  = *(CAN_EXTND_EWLR_REG);
	tim0Reg   = *(CAN_GNRAL_TIM0_REG);
	tim1Reg   = *(CAN_GNRAL_TIM1_REG);
	acrReg[0] = *(CAN_EXTND_ACR0_REG);
	acrReg[1] = *(CAN_EXTND_ACR1_REG);
	acrReg[2] = *(CAN_EXTND_ACR2_REG);
	acrReg[3] = *(CAN_EXTND_ACR3_REG);
	acmReg[0] = *(CAN_EXTND_ACM0_REG);
	acmReg[1] = *(CAN_EXTND_ACM1_REG);
	acmReg[2] = *(CAN_EXTND_ACM2_REG);
	acmReg[3] = *(CAN_EXTND_ACM3_REG);
*/
	can_handl.CAN_Mode = 0x01;
	can_handl.LOM 	   = 0x00;
	can_handl.STM	   = 0x01;
	can_handl.AFM	   = 0x00;
	can_handl.CLKOff   = 0x01;
	can_handl.CD	   = 0x00;
	can_handl.ACR[0]   = 0x00;
	can_handl.ACR[1]   = 0x00;
	can_handl.ACR[2]   = 0x00;
	can_handl.ACR[3]   = 0x00;
	can_handl.ACM[0]   = 0xFF;
	can_handl.ACM[1]   = 0xFF;
	can_handl.ACM[2]   = 0xFF;
	can_handl.ACM[3]   = 0xFF;
	can_handl.B_TIM0   = 0x04;
	can_handl.B_TIM1   = 0x16;
	can_handl.EWL 	   = 0xFF;
	canPeriphInit(&can_handl);
/*
	modeReg   = *(CAN_GNRAL_MODE_REG);
	clkdivReg = *(CAN_GNRAL_CLKDIV_REG);
	errorReg  = *(CAN_EXTND_EWLR_REG);
	tim0Reg   = *(CAN_GNRAL_TIM0_REG);
	tim1Reg   = *(CAN_GNRAL_TIM1_REG);
	acrReg[0] = *(CAN_EXTND_ACR0_REG);
	acrReg[1] = *(CAN_EXTND_ACR1_REG);
	acrReg[2] = *(CAN_EXTND_ACR2_REG);
	acrReg[3] = *(CAN_EXTND_ACR3_REG);
	acmReg[0] = *(CAN_EXTND_ACM0_REG);
	acmReg[1] = *(CAN_EXTND_ACM1_REG);
	acmReg[2] = *(CAN_EXTND_ACM2_REG);
	acmReg[3] = *(CAN_EXTND_ACM3_REG);
*/
	// Interrupt initialization and test
	volatile uint8_t irqReg;	

	irq_handl.RIE	= 0x00;
	irq_handl.TIE	= 0x00;
	irq_handl.EIE	= 0x00;
	irq_handl.OIE	= 0x00;
	irq_handl.WUIE	= 0x00;
	irq_handl.EPIE	= 0x00;
	irq_handl.ALIE	= 0x00;
	irq_handl.BEIE	= 0x00;
	irqEnable(&irq_handl);

	irqReg = *(CAN_EXTND_IRQEN_REG);

	irq_handl.RIE	= 0x01;
	irq_handl.TIE	= 0x01;
	irq_handl.EIE	= 0x01;
	irq_handl.OIE	= 0x01;
	irq_handl.WUIE	= 0x01;
	irq_handl.EPIE	= 0x01;
	irq_handl.ALIE	= 0x01;
	irq_handl.BEIE	= 0x01;
	irqEnable(&irq_handl);

	irqReg = *(CAN_EXTND_IRQEN_REG);

	// Transmit buffer initialization
	tx_handl.ID	      = 0x0AAAAAAA;
	tx_handl.DLC	  = 0x08;
	tx_handl.RTR	  = 0x00;
	tx_handl.FF	      = 0x01;
	tx_handl.TXBuf[0] = 0xAA;
	tx_handl.TXBuf[1] = 0xAA;
	tx_handl.TXBuf[2] = 0xAA;
	tx_handl.TXBuf[3] = 0xAA;
	tx_handl.TXBuf[4] = 0xAA;
	tx_handl.TXBuf[5] = 0xAA;
	tx_handl.TXBuf[6] = 0xAA;
	tx_handl.TXBuf[7] = 0xAA;

	printf("Fill FIFO\n");
	// Fill the FIFO!
	for(loop_msg = 0; loop_msg < 200; loop_msg++) {
		can_handl.CD = (uint8_t)(loop_msg % 8);
		tx_handl.DLC = (uint8_t)(((loop_msg >> 1) % 8)+1);
		*(CAN_GNRAL_CLKDIV_REG) = ((*(CAN_GNRAL_CLKDIV_REG) & ~(0x07)) | (can_handl.CD & 0x07));
		clkdivReg = *(CAN_GNRAL_CLKDIV_REG);
		selfTxRx(&tx_handl,&rx_handl,((uint8_t)(loop_msg & 0x01)),((uint8_t) 0x00));

		rx_buffer[0] = rx_handl.RXBuf[0];
		rx_buffer[1] = rx_handl.RXBuf[1];
		rx_buffer[2] = rx_handl.RXBuf[2];
		rx_buffer[3] = rx_handl.RXBuf[3];
		rx_buffer[4] = rx_handl.RXBuf[4];
		rx_buffer[5] = rx_handl.RXBuf[5];
		rx_buffer[6] = rx_handl.RXBuf[6];
		rx_buffer[7] = rx_handl.RXBuf[7];

		for (unsigned i = 0; i < 8; i++)
			printf("Rx Buffer %d: 0x%02X\n", i, rx_buffer[i]);

		// Generate every configuration
		tx_handl.ID	      = tx_handl.ID ^ 0x1FFFFFFF;
		tx_handl.TXBuf[0] = tx_handl.TXBuf[0] ^ 0xFF;
		tx_handl.TXBuf[1] = tx_handl.TXBuf[1] ^ 0xFF;
		tx_handl.TXBuf[2] = tx_handl.TXBuf[2] ^ 0xFF;
		tx_handl.TXBuf[3] = tx_handl.TXBuf[3] ^ 0xFF;
		tx_handl.TXBuf[4] = tx_handl.TXBuf[4] ^ 0xFF;
		tx_handl.TXBuf[5] = tx_handl.TXBuf[5] ^ 0xFF;
		tx_handl.TXBuf[6] = tx_handl.TXBuf[6] ^ 0xFF;
		tx_handl.TXBuf[7] = tx_handl.TXBuf[7] ^ 0xFF;
	}

	printf("Free FIFO\n");
	// Free the FIFO!
	uint32_t tmp_id;
	for(loop_msg = 0; loop_msg <200; loop_msg++) {
        // Now, save everything in rx_handl
        rx_handl.FF = (*(CAN_EXTND_TRX_FRINF_REG) & (1 << 7)) >> 7;          // Extract FF, RTR and DLC
        rx_handl.RTR = (*(CAN_EXTND_TRX_FRINF_REG) & (1 << 6)) >> 6;
        rx_handl.DLC = *(CAN_EXTND_TRX_FRINF_REG) & 0x0F;
        tmp_id = (*(CAN_EXTND_TRXID1_REG)) << 21;                      	     // Begin to extract ID

        if(rx_handl.FF) {                                                    // If EFF
            tmp_id |= (*(CAN_EXTND_TRXIDE2_REG)) << 13;                  // Complete ID extraction
            tmp_id |= (*(CAN_EXTND_TRXIDE3_REG)) << 5;
            tmp_id |= (*(CAN_EXTND_TRXIDE4_REG) & 0xF8) >> 3;
            rx_handl.ID = tmp_id;

            (rx_handl).RXBuf[0] = *(CAN_EXTND_TRXBE1_REG);               // Write received data in rx_handl
            (rx_handl).RXBuf[1] = *(CAN_EXTND_TRXBE2_REG);
            (rx_handl).RXBuf[2] = *(CAN_EXTND_TRXBE3_REG);
            (rx_handl).RXBuf[3] = *(CAN_EXTND_TRXBE4_REG);
            (rx_handl).RXBuf[4] = *(CAN_EXTND_TRXBE5_REG);
            (rx_handl).RXBuf[5] = *(CAN_EXTND_TRXBE6_REG);
            (rx_handl).RXBuf[6] = *(CAN_EXTND_TRXBE7_REG);
            (rx_handl).RXBuf[7] = *(CAN_EXTND_TRXBE8_REG);
        }
        else {                                                               // If SFF
            tmp_id |= (*(CAN_EXTND_TRXIDS2_REG) & 0xE0) << 13;           // Complete ID extraction
            (rx_handl).ID = tmp_id;

            (rx_handl).RXBuf[0] = *(CAN_EXTND_TRXBS1_REG);               // Write received data in rx_handl
            (rx_handl).RXBuf[1] = *(CAN_EXTND_TRXBS2_REG);
            (rx_handl).RXBuf[2] = *(CAN_EXTND_TRXBS3_REG);
            (rx_handl).RXBuf[3] = *(CAN_EXTND_TRXBS4_REG);
            (rx_handl).RXBuf[4] = *(CAN_EXTND_TRXBS5_REG);
            (rx_handl).RXBuf[5] = *(CAN_EXTND_TRXBS6_REG);
            (rx_handl).RXBuf[6] = *(CAN_EXTND_TRXBS7_REG);
            (rx_handl).RXBuf[7] = *(CAN_EXTND_TRXBS8_REG);
        }

		*(CAN_GNRAL_CMD_REG) = 0x04;
		statusReg = *(CAN_GNRAL_STATUS_REG);
		irqGenReg = *(CAN_GNRAL_IRQ_REG);

		if((*(CAN_GNRAL_STATUS_REG) & 0x02) >> 1)
			*(CAN_GNRAL_CMD_REG) = 0x08;
	}

	printf("Send Messages\n");
	// Send and read a series of messages
	for(loop_msg = 0; loop_msg < 128; loop_msg++) {
        can_handl.CD = (uint8_t)(loop_msg % 8);
        tx_handl.DLC = (uint8_t)(((loop_msg >> 1) % 8)+1);
        *(CAN_GNRAL_CLKDIV_REG) = ((*(CAN_GNRAL_CLKDIV_REG) & ~(0x07)) | (can_handl.CD & 0x07));
        clkdivReg = *(CAN_GNRAL_CLKDIV_REG);
        selfTxRx(&tx_handl,&rx_handl,((uint8_t)(loop_msg & 0x01)),((uint8_t) 0x01));

        rx_buffer[0] = rx_handl.RXBuf[0];
        rx_buffer[1] = rx_handl.RXBuf[1];
        rx_buffer[2] = rx_handl.RXBuf[2];
        rx_buffer[3] = rx_handl.RXBuf[3];
        rx_buffer[4] = rx_handl.RXBuf[4];
        rx_buffer[5] = rx_handl.RXBuf[5];
        rx_buffer[6] = rx_handl.RXBuf[6];
        rx_buffer[7] = rx_handl.RXBuf[7];

        // Generate every configuration
        tx_handl.ID       = tx_handl.ID ^ 0x1FFFFFFF;
        tx_handl.TXBuf[0] = tx_handl.TXBuf[0] ^ 0xFF;
        tx_handl.TXBuf[1] = tx_handl.TXBuf[1] ^ 0xFF;
        tx_handl.TXBuf[2] = tx_handl.TXBuf[2] ^ 0xFF;
        tx_handl.TXBuf[3] = tx_handl.TXBuf[3] ^ 0xFF;
        tx_handl.TXBuf[4] = tx_handl.TXBuf[4] ^ 0xFF;
        tx_handl.TXBuf[5] = tx_handl.TXBuf[5] ^ 0xFF;
        tx_handl.TXBuf[6] = tx_handl.TXBuf[6] ^ 0xFF;
        tx_handl.TXBuf[7] = tx_handl.TXBuf[7] ^ 0xFF;
	}

	printf("Patterns Test\n");
	// All of these patterns have been generated by means of a ATPG script
	// Pattern 1
	can_handl.CAN_Mode = 0x1;
	can_handl.STM = 0x1;
	can_handl.AFM = 0x1;
	can_handl.ACR[0] = 0xd;
	can_handl.ACR[1] = 0x9b;
	can_handl.ACR[2] = 0xbc;
	can_handl.ACR[3] = 0x1;
	can_handl.ACM[0] = 0xff;
	can_handl.ACM[1] = 0xff;
	can_handl.ACM[2] = 0xff;
	can_handl.ACM[3] = 0xf4;
	can_handl.B_TIM0 = 0x04;
	can_handl.B_TIM1 = 0x16;
	canPeriphInit(&can_handl);
	BRP = 0x04 & 0x3F;
	TSEG1 = 0x16 & 0x0F;
	TSEG2 = (0x16 & 0x70) >> 4;
	timeout = 2*(BRP+1)*(TSEG1+TSEG2+3)*4;
	tx_handl.ID = (uint32_t)(0x948a23e);
	tx_handl.DLC = 0x02;
	tx_handl.TXBuf[0] = 0x7;
	tx_handl.TXBuf[1] = 0xb2;
	tx_handl.RTR = 0x00;
	tx_handl.FF = 0x1;
	selfTxRx(&tx_handl,&rx_handl,(uint8_t)(0x00),((uint8_t) 0x00));

	can_handl.CAN_Mode = 0x1;
	can_handl.STM = 0x1;
	can_handl.AFM = 0x0;
	can_handl.ACR[0] = 0x98;
	can_handl.ACR[1] = 0x6a;
	can_handl.ACR[2] = 0xae;
	can_handl.ACR[3] = 0xa6;
	can_handl.ACM[0] = 0xc0;
	can_handl.ACM[1] = 0xfb;
	can_handl.ACM[2] = 0xc4;
	can_handl.ACM[3] = 0xa2;
	can_handl.B_TIM0 = 0x04;
	can_handl.B_TIM1 = 0x16;
	canPeriphInit(&can_handl);
	BRP = 0x04 & 0x3F;
	TSEG1 = 0x16 & 0x0F;
	TSEG2 = (0x16 & 0x70) >> 4;
	timeout = 2*(BRP+1)*(TSEG1+TSEG2+3)*4;
	tx_handl.ID = (uint32_t)(0xaa26f89);
	tx_handl.DLC = 0x02;
	tx_handl.TXBuf[0] = 0x5d;
	tx_handl.TXBuf[1] = 0x1b;
	tx_handl.RTR = 0x00;
	tx_handl.FF = 0x0;
	selfTxRx(&tx_handl,&rx_handl,(uint8_t)(0x00),((uint8_t) 0x00));

	// Pattern 292
	can_handl.CAN_Mode = 0x1;
	can_handl.STM = 0x1;
	can_handl.AFM = 0x1;
	can_handl.ACR[0] = 0x24;
	can_handl.ACR[1] = 0x1d;
	can_handl.ACR[2] = 0x5b;
	can_handl.ACR[3] = 0xc5;
	can_handl.ACM[0] = 0xff;
	can_handl.ACM[1] = 0xd6;
	can_handl.ACM[2] = 0xfb;
	can_handl.ACM[3] = 0x7d;
	can_handl.B_TIM0 = 0x04;
	can_handl.B_TIM1 = 0x16;
	canPeriphInit(&can_handl);
	BRP = 0x04 & 0x3F;
	TSEG1 = 0x16 & 0x0F;
	TSEG2 = (0x16 & 0x70) >> 4;
	timeout = 2*(BRP+1)*(TSEG1+TSEG2+3)*4;
	tx_handl.ID = (uint32_t)(0x59c366d);
	tx_handl.DLC = 0x02;
	tx_handl.TXBuf[0] = 0x56;
	tx_handl.TXBuf[1] = 0x1;
	tx_handl.RTR = 0x00;
	tx_handl.FF = 0x1;
	selfTxRx(&tx_handl,&rx_handl,(uint8_t)(0x00),((uint8_t) 0x00));

	can_handl.CAN_Mode = 0x1;
	can_handl.STM = 0x1;
	can_handl.AFM = 0x0;
	can_handl.ACR[0] = 0xe0;
	can_handl.ACR[1] = 0xee;
	can_handl.ACR[2] = 0x7d;
	can_handl.ACR[3] = 0x65;
	can_handl.ACM[0] = 0x7f;
	can_handl.ACM[1] = 0x7f;
	can_handl.ACM[2] = 0x3b;
	can_handl.ACM[3] = 0xc5;
	can_handl.B_TIM0 = 0x04;
	can_handl.B_TIM1 = 0x16;
	canPeriphInit(&can_handl);
	BRP = 0x04 & 0x3F;
	TSEG1 = 0x16 & 0x0F;
	TSEG2 = (0x16 & 0x70) >> 4;
	timeout = 2*(BRP+1)*(TSEG1+TSEG2+3)*4;
	tx_handl.ID = (uint32_t)(0x1f7e4c0a);
	tx_handl.DLC = 0x02;
	tx_handl.TXBuf[0] = 0x37;
	tx_handl.TXBuf[1] = 0xe0;
	tx_handl.RTR = 0x00;
	tx_handl.FF = 0x0;
	selfTxRx(&tx_handl,&rx_handl,(uint8_t)(0x00),((uint8_t) 0x00));

	can_handl.CAN_Mode = 0x1;
	can_handl.STM = 0x1;
	can_handl.AFM = 0x0;
	can_handl.ACR[0] = 0xe7;
	can_handl.ACR[1] = 0x39;
	can_handl.ACR[2] = 0xa0;
	can_handl.ACR[3] = 0x1f;
	can_handl.ACM[0] = 0x88;
	can_handl.ACM[1] = 0x6f;
	can_handl.ACM[2] = 0x4d;
	can_handl.ACM[3] = 0xb5;
	can_handl.B_TIM0 = 0x04;
	can_handl.B_TIM1 = 0x16;
	canPeriphInit(&can_handl);
	BRP = 0x04 & 0x3F;
	TSEG1 = 0x16 & 0x0F;
	TSEG2 = (0x16 & 0x70) >> 4;
	timeout = 2*(BRP+1)*(TSEG1+TSEG2+3)*4;
	tx_handl.ID = (uint32_t)(0x1f8f59a1);
	tx_handl.DLC = 0x02;
	tx_handl.TXBuf[0] = 0xa0;
	tx_handl.TXBuf[1] = 0x6b;
	tx_handl.RTR = 0x00;
	tx_handl.FF = 0x1;
	selfTxRx(&tx_handl,&rx_handl,(uint8_t)(0x00),((uint8_t) 0x00));

	printf("End SelfTest\n");
	for(wait=0; wait<1000; wait++);
	return 0;
}
