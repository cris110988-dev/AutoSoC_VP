// Copyright (c) 2025 Cadence Design Systems. All rights reserved, worldwide.
//         _
//       c a d e n c e
//
// Author: Cristopher Villegas / ernesto@cadence.com
//
#define CAN_OK 0
#define CAN_RX_TIMEOUT 1
#define CAN_TX_TIMEOUT 2
#define CAN_ID_NOT_ACCEPTED 3

#define CAN_BASE_ADDR 		((uint32_t)(0x00))

// CAN Addressing space common to both BasiCAN and PeliCAN modes
// Mode, Command, Status, Interrupt registers
#define CAN_GNRAL_MODE_REG 	((volatile uint32_t)(CAN_BASE_ADDR + (0x00000000)))
#define CAN_GNRAL_CMD_REG 	((volatile uint32_t)(CAN_BASE_ADDR + (0x00000001)))
#define CAN_GNRAL_STATUS_REG 	((volatile uint32_t)(CAN_BASE_ADDR + (0x00000002)))
#define CAN_GNRAL_IRQ_REG 	((volatile uint32_t)(CAN_BASE_ADDR + (0x00000003)))

// Bus Timing0, Bus Timing1 registers
#define CAN_GNRAL_TIM0_REG 	((volatile uint32_t)(CAN_BASE_ADDR + (0x00000006)))
#define CAN_GNRAL_TIM1_REG 	((volatile uint32_t)(CAN_BASE_ADDR + (0x00000007)))

// Clock Divider register
#define CAN_GNRAL_CLKDIV_REG 	((volatile uint32_t)(CAN_BASE_ADDR + (0x0000001F)))


// CAN Addressing space in BasiCAN Mode
// Acceptance Code, Acceptance Mask, Bus Timing0 , Bus Timing1 registers
#define CAN_BASIC_ACR0_REG 	((volatile uint32_t)(CAN_BASE_ADDR + (0x00000004)))
#define CAN_BASIC_ACM0_REG 	((volatile uint32_t)(CAN_BASE_ADDR + (0x00000005)))

// TX registers (ID, RTR, DLC, DATA[0:7])
#define CAN_BASIC_TXB0_REG 	((volatile uint32_t)(CAN_BASE_ADDR + (0x0000000A)))
#define CAN_BASIC_TXB1_REG 	((volatile uint32_t)(CAN_BASE_ADDR + (0x0000000B)))
#define CAN_BASIC_TXB2_REG 	((volatile uint32_t)(CAN_BASE_ADDR + (0x0000000C)))
#define CAN_BASIC_TXB3_REG 	((volatile uint32_t)(CAN_BASE_ADDR + (0x0000000D)))
#define CAN_BASIC_TXB4_REG 	((volatile uint32_t)(CAN_BASE_ADDR + (0x0000000E)))
#define CAN_BASIC_TXB5_REG 	((volatile uint32_t)(CAN_BASE_ADDR + (0x0000000F)))
#define CAN_BASIC_TXB6_REG 	((volatile uint32_t)(CAN_BASE_ADDR + (0x00000010)))
#define CAN_BASIC_TXB7_REG 	((volatile uint32_t)(CAN_BASE_ADDR + (0x00000011)))
#define CAN_BASIC_TXB8_REG 	((volatile uint32_t)(CAN_BASE_ADDR + (0x00000012)))
#define CAN_BASIC_TXB9_REG 	((volatile uint32_t)(CAN_BASE_ADDR + (0x00000013)))

// RX registers (ID, RTR, DLC, DATA[0:7])
#define CAN_BASIC_RXB0_REG	((volatile uint32_t)(CAN_BASE_ADDR + (0x00000014)))
#define CAN_BASIC_RXB1_REG	((volatile uint32_t)(CAN_BASE_ADDR + (0x00000015)))
#define CAN_BASIC_RXB2_REG	((volatile uint32_t)(CAN_BASE_ADDR + (0x00000016)))
#define CAN_BASIC_RXB3_REG	((volatile uint32_t)(CAN_BASE_ADDR + (0x00000017)))
#define CAN_BASIC_RXB4_REG	((volatile uint32_t)(CAN_BASE_ADDR + (0x00000018)))
#define CAN_BASIC_RXB5_REG	((volatile uint32_t)(CAN_BASE_ADDR + (0x00000019)))
#define CAN_BASIC_RXB6_REG	((volatile uint32_t)(CAN_BASE_ADDR + (0x0000001A)))
#define CAN_BASIC_RXB7_REG	((volatile uint32_t)(CAN_BASE_ADDR + (0x0000001B)))
#define CAN_BASIC_RXB8_REG	((volatile uint32_t)(CAN_BASE_ADDR + (0x0000001C)))
#define CAN_BASIC_RXB9_REG	((volatile uint32_t)(CAN_BASE_ADDR + (0x0000001D)))


// CAN Addessign space in PeliCAN Mode
// Interrupt Enable register
#define CAN_EXTND_IRQEN_REG	((volatile uint32_t)(CAN_BASE_ADDR + (0x00000004)))

// Bus Timing0, Bus Timing1, Arbitration Lost Capture, Error Code Capture, RX and TX error counter registers
#define CAN_EXTND_ALC_REG	((volatile uint32_t)(CAN_BASE_ADDR + (0x0000000B)))
#define CAN_EXTND_ECC_REG	((volatile uint32_t)(CAN_BASE_ADDR + (0x0000000C)))
#define CAN_EXTND_EWLR_REG	((volatile uint32_t)(CAN_BASE_ADDR + (0x0000000D)))
#define CAN_EXTND_RXEC_REG	((volatile uint32_t)(CAN_BASE_ADDR + (0x0000000E)))
#define CAN_EXTND_TXEC_REG	((volatile uint32_t)(CAN_BASE_ADDR + (0x0000000F)))

// Extended Frame TX/RX registers
#define CAN_EXTND_TRX_FRINF_REG	((volatile uint32_t)(CAN_BASE_ADDR + (0x00000010)))
#define CAN_EXTND_TRXID1_REG	((volatile uint32_t)(CAN_BASE_ADDR + (0x00000011)))
#define CAN_EXTND_TRXIDE2_REG	((volatile uint32_t)(CAN_BASE_ADDR + (0x00000012)))
#define CAN_EXTND_TRXIDE3_REG	((volatile uint32_t)(CAN_BASE_ADDR + (0x00000013)))
#define CAN_EXTND_TRXIDE4_REG	((volatile uint32_t)(CAN_BASE_ADDR + (0x00000014)))
#define CAN_EXTND_TRXBE1_REG	((volatile uint32_t)(CAN_BASE_ADDR + (0x00000015)))
#define CAN_EXTND_TRXBE2_REG	((volatile uint32_t)(CAN_BASE_ADDR + (0x00000016)))
#define CAN_EXTND_TRXBE3_REG	((volatile uint32_t)(CAN_BASE_ADDR + (0x00000017)))
#define CAN_EXTND_TRXBE4_REG	((volatile uint32_t)(CAN_BASE_ADDR + (0x00000018)))
#define CAN_EXTND_TRXBE5_REG	((volatile uint32_t)(CAN_BASE_ADDR + (0x00000019)))
#define CAN_EXTND_TRXBE6_REG	((volatile uint32_t)(CAN_BASE_ADDR + (0x0000001A)))
#define CAN_EXTND_TRXBE7_REG	((volatile uint32_t)(CAN_BASE_ADDR + (0x0000001B)))
#define CAN_EXTND_TRXBE8_REG	((volatile uint32_t)(CAN_BASE_ADDR + (0x0000001C)))

// Standard Frame TX/RX registers
#define CAN_EXTND_TRXIDS2_REG	((volatile uint32_t)(CAN_BASE_ADDR + (0x00000012)))
#define CAN_EXTND_TRXBS1_REG	((volatile uint32_t)(CAN_BASE_ADDR + (0x00000013)))
#define CAN_EXTND_TRXBS2_REG	((volatile uint32_t)(CAN_BASE_ADDR + (0x00000014)))
#define CAN_EXTND_TRXBS3_REG	((volatile uint32_t)(CAN_BASE_ADDR + (0x00000015)))
#define CAN_EXTND_TRXBS4_REG	((volatile uint32_t)(CAN_BASE_ADDR + (0x00000016)))
#define CAN_EXTND_TRXBS5_REG	((volatile uint32_t)(CAN_BASE_ADDR + (0x00000017)))
#define CAN_EXTND_TRXBS6_REG	((volatile uint32_t)(CAN_BASE_ADDR + (0x00000018)))
#define CAN_EXTND_TRXBS7_REG	((volatile uint32_t)(CAN_BASE_ADDR + (0x00000019)))
#define CAN_EXTND_TRXBS8_REG	((volatile uint32_t)(CAN_BASE_ADDR + (0x0000001A)))

// Acceptance Code and Mask [0:3] registers
#define CAN_EXTND_ACR0_REG	((volatile uint32_t)(CAN_BASE_ADDR + (0x00000010)))
#define CAN_EXTND_ACR1_REG	((volatile uint32_t)(CAN_BASE_ADDR + (0x00000011)))
#define CAN_EXTND_ACR2_REG	((volatile uint32_t)(CAN_BASE_ADDR + (0x00000012)))
#define CAN_EXTND_ACR3_REG	((volatile uint32_t)(CAN_BASE_ADDR + (0x00000013)))
#define CAN_EXTND_ACM0_REG	((volatile uint32_t)(CAN_BASE_ADDR + (0x00000014)))
#define CAN_EXTND_ACM1_REG	((volatile uint32_t)(CAN_BASE_ADDR + (0x00000015)))
#define CAN_EXTND_ACM2_REG	((volatile uint32_t)(CAN_BASE_ADDR + (0x00000016)))
#define CAN_EXTND_ACM3_REG	((volatile uint32_t)(CAN_BASE_ADDR + (0x00000017)))

// Other registers
#define CAN_EXTND_RXMSGCNT_REG	((volatile uint32_t)(CAN_BASE_ADDR + (0x0000001D)))
#define CAN_EXTND_RXBSA_REG	((volatile uint32_t)(CAN_BASE_ADDR + (0x0000001E)))
#define CAN_EXTND_FIFOADDR_REG	((volatile uint32_t)(CAN_BASE_ADDR + (0x00000020)))
#define CAN_EXTND_TXADDR_REG	((volatile uint32_t)(CAN_BASE_ADDR + (0x00000060)))
#define CAN_EXTND_RAMF1_REG	((volatile uint32_t)(CAN_BASE_ADDR + (0x0000006D)))
#define CAN_EXTND_RAMF2_REG	((volatile uint32_t)(CAN_BASE_ADDR + (0x0000006E)))
#define CAN_EXTND_RAMF3_REG	((volatile uint32_t)(CAN_BASE_ADDR + (0x0000006F)))
