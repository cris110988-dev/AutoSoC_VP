/********************************************
 ******** CAN_DRIVER header file ************
 ********************************************/

/*****************************************************************************************
 ** Here we define all of the macros and data types necessary for CAN bus communication **
 *****************************************************************************************/
//#include <stdio.h>
#include <stdint.h>
#include <uart.h>
#include <printf.h>

typedef unsigned char uint8_t;
typedef unsigned short uint16_t;
//typedef unsigned int uint32_t;

#define CAN_OK 0
#define CAN_RX_TIMEOUT 1
#define CAN_TX_TIMEOUT 2
#define CAN_ID_NOT_ACCEPTED 3

#define CAN_BASE_ADDR 		((uint32_t)(0x9F000000))

// CAN Addressing space common to both BasiCAN and PeliCAN modes
// Mode, Command, Status, Interrupt registers
#define CAN_GNRAL_MODE_REG 	((volatile uint32_t*)(CAN_BASE_ADDR + (0x00000000 << 2)))
#define CAN_GNRAL_CMD_REG 	((volatile uint32_t*)(CAN_BASE_ADDR + (0x00000001 << 2)))
#define CAN_GNRAL_STATUS_REG ((volatile uint32_t*)(CAN_BASE_ADDR + (0x00000002 << 2)))
#define CAN_GNRAL_IRQ_REG 	((volatile uint32_t*)(CAN_BASE_ADDR + (0x00000003 << 2)))

// Bus Timing0, Bus Timing1 registers
#define CAN_GNRAL_TIM0_REG 	((volatile uint32_t*)(CAN_BASE_ADDR + (0x00000006 << 2)))
#define CAN_GNRAL_TIM1_REG 	((volatile uint32_t*)(CAN_BASE_ADDR + (0x00000007 << 2)))

// Clock Divider register
#define CAN_GNRAL_CLKDIV_REG 	((volatile uint32_t*)(CAN_BASE_ADDR + (0x0000001F << 2)))


// CAN Addressing space in BasiCAN Mode
// Acceptance Code, Acceptance Mask, Bus Timing0 , Bus Timing1 registers
#define CAN_BASIC_ACR0_REG 	((volatile uint32_t*)(CAN_BASE_ADDR + (0x00000004 << 2)))
#define CAN_BASIC_ACM0_REG 	((volatile uint32_t*)(CAN_BASE_ADDR + (0x00000005 << 2)))

// TX registers (ID, RTR, DLC, DATA[0:7])
#define CAN_BASIC_TXB0_REG 	((volatile uint32_t*)(CAN_BASE_ADDR + (0x0000000A << 2)))
#define CAN_BASIC_TXB1_REG 	((volatile uint32_t*)(CAN_BASE_ADDR + (0x0000000B << 2)))
#define CAN_BASIC_TXB2_REG 	((volatile uint32_t*)(CAN_BASE_ADDR + (0x0000000C << 2)))
#define CAN_BASIC_TXB3_REG 	((volatile uint32_t*)(CAN_BASE_ADDR + (0x0000000D << 2)))
#define CAN_BASIC_TXB4_REG 	((volatile uint32_t*)(CAN_BASE_ADDR + (0x0000000E << 2)))
#define CAN_BASIC_TXB5_REG 	((volatile uint32_t*)(CAN_BASE_ADDR + (0x0000000F << 2)))
#define CAN_BASIC_TXB6_REG 	((volatile uint32_t*)(CAN_BASE_ADDR + (0x00000010 << 2)))
#define CAN_BASIC_TXB7_REG 	((volatile uint32_t*)(CAN_BASE_ADDR + (0x00000011 << 2)))
#define CAN_BASIC_TXB8_REG 	((volatile uint32_t*)(CAN_BASE_ADDR + (0x00000012 << 2)))
#define CAN_BASIC_TXB9_REG 	((volatile uint32_t*)(CAN_BASE_ADDR + (0x00000013 << 2)))

// RX registers (ID, RTR, DLC, DATA[0:7])
#define CAN_BASIC_RXB0_REG	((volatile uint32_t*)(CAN_BASE_ADDR + (0x00000014 << 2)))
#define CAN_BASIC_RXB1_REG	((volatile uint32_t*)(CAN_BASE_ADDR + (0x00000015 << 2)))
#define CAN_BASIC_RXB2_REG	((volatile uint32_t*)(CAN_BASE_ADDR + (0x00000016 << 2)))
#define CAN_BASIC_RXB3_REG	((volatile uint32_t*)(CAN_BASE_ADDR + (0x00000017 << 2)))
#define CAN_BASIC_RXB4_REG	((volatile uint32_t*)(CAN_BASE_ADDR + (0x00000018 << 2)))
#define CAN_BASIC_RXB5_REG	((volatile uint32_t*)(CAN_BASE_ADDR + (0x00000019 << 2)))
#define CAN_BASIC_RXB6_REG	((volatile uint32_t*)(CAN_BASE_ADDR + (0x0000001A << 2)))
#define CAN_BASIC_RXB7_REG	((volatile uint32_t*)(CAN_BASE_ADDR + (0x0000001B << 2)))
#define CAN_BASIC_RXB8_REG	((volatile uint32_t*)(CAN_BASE_ADDR + (0x0000001C << 2)))
#define CAN_BASIC_RXB9_REG	((volatile uint32_t*)(CAN_BASE_ADDR + (0x0000001D << 2)))


// CAN Addessign space in PeliCAN Mode
// Interrupt Enable register
#define CAN_EXTND_IRQEN_REG	((volatile uint32_t*)(CAN_BASE_ADDR + (0x00000004 << 2)))

// Bus Timing0, Bus Timing1, Arbitration Lost Capture, Error Code Capture, RX and TX error counter registers
#define CAN_EXTND_ALC_REG	((volatile uint32_t*)(CAN_BASE_ADDR + (0x0000000B << 2)))
#define CAN_EXTND__REG	((volatile uint32_t*)(CAN_BASE_ADDR + (0x0000000C << 2)))
#define CAN_EXTND_EWLR_REG	((volatile uint32_t*)(CAN_BASE_ADDR + (0x0000000D << 2)))
#define CAN_EXTND_RXEC_REG	((volatile uint32_t*)(CAN_BASE_ADDR + (0x0000000E << 2)))
#define CAN_EXTND_TXEC_REG	((volatile uint32_t*)(CAN_BASE_ADDR + (0x0000000F << 2)))

// Extended Frame TX/RX registers
#define CAN_EXTND_TRX_FRINF_REG	((volatile uint32_t*)(CAN_BASE_ADDR + (0x00000010 << 2)))
#define CAN_EXTND_TRXID1_REG	((volatile uint32_t*)(CAN_BASE_ADDR + (0x00000011 << 2)))
#define CAN_EXTND_TRXIDE2_REG	((volatile uint32_t*)(CAN_BASE_ADDR + (0x00000012 << 2)))
#define CAN_EXTND_TRXIDE3_REG	((volatile uint32_t*)(CAN_BASE_ADDR + (0x00000013 << 2)))
#define CAN_EXTND_TRXIDE4_REG	((volatile uint32_t*)(CAN_BASE_ADDR + (0x00000014 << 2)))
#define CAN_EXTND_TRXBE1_REG	((volatile uint32_t*)(CAN_BASE_ADDR + (0x00000015 << 2)))
#define CAN_EXTND_TRXBE2_REG	((volatile uint32_t*)(CAN_BASE_ADDR + (0x00000016 << 2)))
#define CAN_EXTND_TRXBE3_REG	((volatile uint32_t*)(CAN_BASE_ADDR + (0x00000017 << 2)))
#define CAN_EXTND_TRXBE4_REG	((volatile uint32_t*)(CAN_BASE_ADDR + (0x00000018 << 2)))
#define CAN_EXTND_TRXBE5_REG	((volatile uint32_t*)(CAN_BASE_ADDR + (0x00000019 << 2)))
#define CAN_EXTND_TRXBE6_REG	((volatile uint32_t*)(CAN_BASE_ADDR + (0x0000001A << 2)))
#define CAN_EXTND_TRXBE7_REG	((volatile uint32_t*)(CAN_BASE_ADDR + (0x0000001B << 2)))
#define CAN_EXTND_TRXBE8_REG	((volatile uint32_t*)(CAN_BASE_ADDR + (0x0000001C << 2)))

// Standard Frame TX/RX registers
#define CAN_EXTND_TRXIDS2_REG	((volatile uint32_t*)(CAN_BASE_ADDR + (0x00000012 << 2)))
#define CAN_EXTND_TRXBS1_REG	((volatile uint32_t*)(CAN_BASE_ADDR + (0x00000013 << 2)))
#define CAN_EXTND_TRXBS2_REG	((volatile uint32_t*)(CAN_BASE_ADDR + (0x00000014 << 2)))
#define CAN_EXTND_TRXBS3_REG	((volatile uint32_t*)(CAN_BASE_ADDR + (0x00000015 << 2)))
#define CAN_EXTND_TRXBS4_REG	((volatile uint32_t*)(CAN_BASE_ADDR + (0x00000016 << 2)))
#define CAN_EXTND_TRXBS5_REG	((volatile uint32_t*)(CAN_BASE_ADDR + (0x00000017 << 2)))
#define CAN_EXTND_TRXBS6_REG	((volatile uint32_t*)(CAN_BASE_ADDR + (0x00000018 << 2)))
#define CAN_EXTND_TRXBS7_REG	((volatile uint32_t*)(CAN_BASE_ADDR + (0x00000019 << 2)))
#define CAN_EXTND_TRXBS8_REG	((volatile uint32_t*)(CAN_BASE_ADDR + (0x0000001A << 2)))

// Acceptance Code and Mask [0:3] registers
#define CAN_EXTND_ACR0_REG	((volatile uint32_t*)(CAN_BASE_ADDR + (0x00000010 << 2)))
#define CAN_EXTND_ACR1_REG	((volatile uint32_t*)(CAN_BASE_ADDR + (0x00000011 << 2)))
#define CAN_EXTND_ACR2_REG	((volatile uint32_t*)(CAN_BASE_ADDR + (0x00000012 << 2)))
#define CAN_EXTND_ACR3_REG	((volatile uint32_t*)(CAN_BASE_ADDR + (0x00000013 << 2)))
#define CAN_EXTND_ACM0_REG	((volatile uint32_t*)(CAN_BASE_ADDR + (0x00000014 << 2)))
#define CAN_EXTND_ACM1_REG	((volatile uint32_t*)(CAN_BASE_ADDR + (0x00000015 << 2)))
#define CAN_EXTND_ACM2_REG	((volatile uint32_t*)(CAN_BASE_ADDR + (0x00000016 << 2)))
#define CAN_EXTND_ACM3_REG	((volatile uint32_t*)(CAN_BASE_ADDR + (0x00000017 << 2)))

// Other registers
#define CAN_EXTND_RXMSGCNT_REG	((volatile uint32_t*)(CAN_BASE_ADDR + (0x0000001D << 2)))
#define CAN_EXTND_RXBSA_REG	((volatile uint32_t*)(CAN_BASE_ADDR + (0x0000001E << 2)))
#define CAN_EXTND_FIFOADDR_REG	((volatile uint32_t*)(CAN_BASE_ADDR + (0x00000020 << 2)))
#define CAN_EXTND_TXADDR_REG	((volatile uint32_t*)(CAN_BASE_ADDR + (0x00000060 << 2)))
#define CAN_EXTND_RAMF1_REG	((volatile uint32_t*)(CAN_BASE_ADDR + (0x0000006D << 2)))
#define CAN_EXTND_RAMF2_REG	((volatile uint32_t*)(CAN_BASE_ADDR + (0x0000006E << 2)))
#define CAN_EXTND_RAMF3_REG	((volatile uint32_t*)(CAN_BASE_ADDR + (0x0000006F << 2)))

/* HOW DO THE BIT TIMING SETTINGS IN THE CAN PERIPHERAL WORK
 * First of all, we start with the XTAL clk signal, coming from the outside. What we do is to define a CAN system clokc t_scl = 2*t_xtal*(32*BRP5 + 16*BRP4 + 8*BRP3 + 4*BRP2 + 2*BRP1 + BRP0 + 1) BRP is the Baud Rate Prescaler.
 * To compensate for phase shifts between clock oscillators of different bus controllers, any bus controller must re-synchronize on any relevant signal edge of the current transmission.
 * The synchronization jump width defines the maximum number of clock cycles a bit period may be shortened or lengthened by one re-synchronization: t_sjw = t_scl*(2*SJW1 + SJW0 + 1)
 * The bit timing of the CAN protocol is divided as follows: 1 cycle for the synchronization segment (1 t_scl), then we've the Time_Segment1 and the Time_Segment2. Sampling when receiving a signal occurs
 * at the end of the first time_segment/beginning of the second one, or, if SAM is set, in the two previous cycles as well. The final bit timing is equal to: t_bit = t_syngseg + t_seg1 + t_seg2.
 * t_seg1 = t_scl*(8*TSEG1_3 + 4*TSEG1_2 + 2*TSEG1_1 + TSEG1_0 + 1)
 * t_seg2 = t_scl*(4*TSEG2_2 + 2*TSEG2_1 + TSEG2_0 + 1)
 */

// Handler used to initialize the peripheral
typedef struct {

	uint8_t CAN_Mode;	// Selects between BasiCAN (1'b0) and PeliCAN (1'b1) mode
	uint8_t LOM;		// Listen Only Mode => 1'b0: the CAN controller would give no acknowledge to the CAN-bus, even if a message is received successfully ; 1'b1: normal functioning
	uint8_t STM;		// Self Test Mode => 1'b0: the CAN controller will perform a successful transmission, even if there is no acknowledge received ; 1'b1: an acknowledge is necessary
	uint8_t AFM;		// Acceptance Filter Mode => 1'b0: two filters each with the length of 16 bit are active ; 1'b1: one filter with the length of 32 bit is active
	uint8_t CLKOff;		// If this bit is set, Clkout is not enabled
	uint8_t CD;		// Divider for the clokout signal (111 -> clkout = clkin, from 000 to 101 divide clkin by multiples of 2 (ie 2,4,6,8,10,12,14))
	uint8_t ACR[4];		// Acceptance Code
	uint8_t ACM[4];		// Acceptance Mask
	uint8_t B_TIM0;		// Bus Timing0 reg: |SJW1 |SJW0	  |BRP5	  |BRP4	  |BRP3	  |BRP2	  |BRP1	  |BRP0	  |
	uint8_t B_TIM1;		// Bus Timing1 reg: |SAM  |TSEG2_2|TSEG2_1|TSEG2_0|TSEG1_3|TSEG1_2|TSEG1_1|TSEG1_0|
	uint8_t EWL;		// Error Warning Limit, value @ reset 0x60 (beyond this value an error is raised)
	uint8_t RBSA;		// Rx Buffer Start Address

} CANPeripHandler;

// IRQ Enable handler struct data
typedef struct {

	uint8_t RIE;		// Receive Interrupt Enable
	uint8_t TIE;		// Transmit Interrupt Enable
	uint8_t EIE;		// Error Warning Interrupt Enable
	uint8_t OIE;		// Data Overrun Interrupt Enable
	uint8_t WUIE;		// Wake-Up Interrupt Enable
	uint8_t EPIE;		// Error Passive Interrupt Enable
	uint8_t ALIE;		// Arbitration Lost Interrupt Enable
	uint8_t BEIE;		// Bus Error Interrupt Enable

} CANIRQHandler;

// TX Message Handler struct data
typedef struct {
	
	uint32_t ID;		// Identifier of the message
	uint8_t DLC;		// Data Length Code: no of bytes to be sent (1-8)
	uint8_t RTR;		// Remote Transfer Request
	uint8_t FF;		// Frame Format (valid only in Extended CAN Mode): 0 -> STD Frame, 1 -> EXT Frame
	uint8_t TXBuf[8];	// 8 bytes TX buffer

} TXMsgHandler;

// RX Message Handler struct data
typedef struct {

	uint32_t ID;		// Identifier of the message
	uint8_t DLC;		// Data Length Code: no of bytes to be received (1-8)
	uint8_t RTR;		// Remote Transfer Request
	uint8_t FF;		// Frame Format (valid only in Extended CAN Mode): 0 -> STD Frame, 1 -> EXT Frame
	uint8_t RXBuf[8];	// 8 bytes RX buffer

} RXMsgHandler; 

/*****************************
 **** Function Prototypes ****
 *****************************/

int canPeriphInit(CANPeripHandler* can_handl);
int irqEnable(CANIRQHandler* irq_handl);
int transmitMsg(TXMsgHandler* tx_handl, uint32_t timeout);
int receiveMsg(RXMsgHandler* rx_handl, uint32_t timeout);
int selfTxRx(TXMsgHandler* tx_handl, RXMsgHandler* rx_handl, uint8_t single_shot, uint8_t auto_clean);
//int transmitMsg_IT();
//int receiveMsg_IT();
