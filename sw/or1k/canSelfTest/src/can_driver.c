#include "can_driver.h"

// Initialize CAN Controller according to user specifications
int canPeriphInit(CANPeripHandler* can_handl) {

        int i = 0;
        uint32_t auxCanGnralReg = 0x0;
	
        // Enter Reset Mode
	*(CAN_GNRAL_MODE_REG) = 0x01;
        //Sleep
        for(i=0;i<10;i++);
	*(CAN_GNRAL_MODE_REG) = 0x01;

	// Set CLKDIV register
	uint8_t tmp_clkdiv = ((*can_handl).CD & 0x07);
	tmp_clkdiv += (((*can_handl).CLKOff & 0x01) << 3);
	tmp_clkdiv += (((*can_handl).CAN_Mode & 0x01) << 7);
		
	*(CAN_GNRAL_CLKDIV_REG) = tmp_clkdiv;


	// Set Acceptance Code and Mask registers
	if(!((*can_handl).CAN_Mode & 0x01)) {
		*(CAN_BASIC_ACM0_REG) = (*can_handl).ACM[0];
		*(CAN_BASIC_ACR0_REG) = (*can_handl).ACR[0];
	}
	else {
        /* Original
        *(CAN_GNRAL_MODE_REG) &= ~(7 << 1);     // Reset Self Test Mode, Listen Only Mode and Acceptance Filter Mode bits
        *(CAN_GNRAL_MODE_REG) |= (((*can_handl).AFM & 0x01) << 3) | (((*can_handl).STM & 0x01) << 2) | (((*can_handl).LOM & 0x01) << 1);
        */

        auxCanGnralReg = *(CAN_GNRAL_MODE_REG);
        auxCanGnralReg &= ~(7 << 1);
        *(CAN_GNRAL_MODE_REG) = auxCanGnralReg;
        *(CAN_GNRAL_MODE_REG) = auxCanGnralReg;


        auxCanGnralReg = *(CAN_GNRAL_MODE_REG);
        auxCanGnralReg |= (((*can_handl).AFM & 0x01) << 3) | (((*can_handl).STM & 0x01) << 2) | (((*can_handl).LOM & 0x01) << 1);
        *(CAN_GNRAL_MODE_REG) = auxCanGnralReg;
        *(CAN_GNRAL_MODE_REG) = auxCanGnralReg;        

		*(CAN_EXTND_ACM0_REG) = (*can_handl).ACM[0];
		*(CAN_EXTND_ACM1_REG) = (*can_handl).ACM[1];
		*(CAN_EXTND_ACM2_REG) = (*can_handl).ACM[2];
		*(CAN_EXTND_ACM3_REG) = (*can_handl).ACM[3];
		*(CAN_EXTND_ACR0_REG) = (*can_handl).ACR[0];
		*(CAN_EXTND_ACR1_REG) = (*can_handl).ACR[1];
		*(CAN_EXTND_ACR2_REG) = (*can_handl).ACR[2];
		*(CAN_EXTND_ACR3_REG) = (*can_handl).ACR[3];
		*(CAN_EXTND_EWLR_REG) = (*can_handl).EWL;
		*(CAN_EXTND_RXBSA_REG) = (*can_handl).RBSA;
	}

	// Set Bus Timing 0/1 registers
	*(CAN_GNRAL_TIM0_REG) = (*can_handl).B_TIM0;
	*(CAN_GNRAL_TIM1_REG) = (*can_handl).B_TIM1;	

	// Exit Reset Mode
	// Original: *(CAN_GNRAL_MODE_REG) &= ~(0x01);
    auxCanGnralReg = *(CAN_GNRAL_MODE_REG);
	auxCanGnralReg &= ~(0x01);
    *(CAN_GNRAL_MODE_REG) = auxCanGnralReg;
    *(CAN_GNRAL_MODE_REG) = auxCanGnralReg;

    //Sleep
    //for(i=0;i<100;i++);

	return CAN_OK;
}


// Enable all of the interrupts requested by the user
int irqEnable(CANIRQHandler* irq_handl) {

	// Check CAN Mode
	volatile uint8_t can_mode = (*(CAN_GNRAL_CLKDIV_REG) & (1 << 7)) >> 7;

	if(!can_mode) { // If we're in BasiCAN mode
		uint8_t tmp_irqen = (((*irq_handl).RIE & 0x01) << 1); // Write in a temporary variable all interrupt enables
		tmp_irqen += (((*irq_handl).TIE & 0x01) << 2);	
		tmp_irqen += (((*irq_handl).EIE & 0x01) << 3);	
		tmp_irqen += (((*irq_handl).OIE & 0x01) << 4);	

		volatile uint8_t mode_reg = *(CAN_GNRAL_MODE_REG); // Copy mode register (we will overwrite interrupts and keep everything else)
		mode_reg &= ~(0x0F << 1);
		mode_reg += tmp_irqen;

		*(CAN_GNRAL_MODE_REG) = mode_reg;
	}
	else { // If we're in PeliCAN Mode, enable
		uint8_t tmp_irqen = (((*irq_handl).RIE & 0x01) << 0);
		tmp_irqen += (((*irq_handl).TIE & 0x01) << 1);	
		tmp_irqen += (((*irq_handl).EIE & 0x01) << 2);	
		tmp_irqen += (((*irq_handl).OIE & 0x01) << 3);		
		tmp_irqen += (((*irq_handl).WUIE & 0x01) << 4);
		tmp_irqen += (((*irq_handl).EPIE & 0x01) << 5);
		tmp_irqen += (((*irq_handl).ALIE & 0x01) << 6);
		tmp_irqen += (((*irq_handl).BEIE & 0x01) << 7);

		*(CAN_EXTND_IRQEN_REG) = tmp_irqen;
	}
	return CAN_OK;
}

// Function to send a message in polling mode
int transmitMsg(TXMsgHandler* tx_handl, uint32_t timeout) {
	
	volatile uint8_t can_mode = (*(CAN_GNRAL_CLKDIV_REG) & (1 << 7)) >> 7;

	if(!can_mode) {
		// Decouple the ID into two registers: TXB0 holds ID[10:3]
		*(CAN_BASIC_TXB0_REG) = ((*tx_handl).ID & 0x000007F8) >> 3;

		// TXB1 holds ID[2:0], RTR, DLC[3:0]
		uint32_t tmp_txb1 = (*tx_handl).DLC;
		tmp_txb1 += ((*tx_handl).RTR & 0x01) << 4;
		tmp_txb1 += ((*tx_handl).ID & 0x00000007) << 5;
		*(CAN_BASIC_TXB1_REG) = tmp_txb1;

		// Now write the data buffer
		*(CAN_BASIC_TXB2_REG) = (*tx_handl).TXBuf[0];
		*(CAN_BASIC_TXB3_REG) = (*tx_handl).TXBuf[1];
		*(CAN_BASIC_TXB4_REG) = (*tx_handl).TXBuf[2];
		*(CAN_BASIC_TXB5_REG) = (*tx_handl).TXBuf[3];
		*(CAN_BASIC_TXB6_REG) = (*tx_handl).TXBuf[4];
		*(CAN_BASIC_TXB7_REG) = (*tx_handl).TXBuf[5];
		*(CAN_BASIC_TXB8_REG) = (*tx_handl).TXBuf[6];
		*(CAN_BASIC_TXB9_REG) = (*tx_handl).TXBuf[7];
	}
	else {
		// TX Frame Information Regsiter holds the DLC in its 4 LSBs and the RTR and FF in the 6th/7th bits
		uint8_t tx_frame_info = (*tx_handl).DLC;
		tx_frame_info += ((*tx_handl).RTR & 0x01) << 6;
		tx_frame_info += ((*tx_handl).FF & 0x01) << 7;

		*(CAN_EXTND_TRX_FRINF_REG) = tx_frame_info;
	
		// Now write Identifier registers depending whether we've a Standard Frame Format (SFF) or Extended Frame Format (EFF)
		*(CAN_EXTND_TRXID1_REG) = ((*tx_handl).ID & 0x1FE00000) >> 21;

		if((*tx_handl).FF & 0x01) { // If we've EFF
			*(CAN_EXTND_TRXIDE2_REG) = ((*tx_handl).ID & 0x001FE000) >> 13;
			*(CAN_EXTND_TRXIDE3_REG) = ((*tx_handl).ID & 0x00001FE0) >> 5;

			uint8_t trxide4 = 0x00;
			trxide4 |= ((*tx_handl).RTR & 0x01) << 2;
			trxide4 |= ((*tx_handl).ID & 0x1F) << 3;
			*(CAN_EXTND_TRXIDE4_REG) = trxide4 ;

			*(CAN_EXTND_TRXBE1_REG) = (*tx_handl).TXBuf[0];
			*(CAN_EXTND_TRXBE2_REG) = (*tx_handl).TXBuf[1];
			*(CAN_EXTND_TRXBE3_REG) = (*tx_handl).TXBuf[2];
			*(CAN_EXTND_TRXBE4_REG) = (*tx_handl).TXBuf[3];
			*(CAN_EXTND_TRXBE5_REG) = (*tx_handl).TXBuf[4];
			*(CAN_EXTND_TRXBE6_REG) = (*tx_handl).TXBuf[5];
			*(CAN_EXTND_TRXBE7_REG) = (*tx_handl).TXBuf[6];
			*(CAN_EXTND_TRXBE8_REG) = (*tx_handl).TXBuf[7];
		}
		else { // If we've SFF
			uint8_t trxids2 = 0x00;
			trxids2 |= ((*tx_handl).RTR & 0x01) << 4;
			trxids2 |= ((*tx_handl).ID & 0x001C0000) >> 13;
			*(CAN_EXTND_TRXIDS2_REG) = trxids2 ;

			*(CAN_EXTND_TRXBS1_REG) = (*tx_handl).TXBuf[0];
			*(CAN_EXTND_TRXBS2_REG) = (*tx_handl).TXBuf[1];
			*(CAN_EXTND_TRXBS3_REG) = (*tx_handl).TXBuf[2];
			*(CAN_EXTND_TRXBS4_REG) = (*tx_handl).TXBuf[3];
			*(CAN_EXTND_TRXBS5_REG) = (*tx_handl).TXBuf[4];
			*(CAN_EXTND_TRXBS6_REG) = (*tx_handl).TXBuf[5];
			*(CAN_EXTND_TRXBS7_REG) = (*tx_handl).TXBuf[6];
			*(CAN_EXTND_TRXBS8_REG) = (*tx_handl).TXBuf[7];
		}
	}

	uint32_t cnt = 0;
	volatile uint32_t* status_ptr = CAN_GNRAL_STATUS_REG;	

	// Send msg
	*(CAN_GNRAL_CMD_REG) = 0x01;

	// Wait for SOT (Start of Transmission)
	while(!((*status_ptr & 0x20) >> 5));

	// Once the peripheral has started the transmission, wait for it to finish/the timeout
	//while((((*status_ptr) & 0x20) >> 5 || ((*status_ptr) & 0x40) >> 6) && (cnt < timeout)) ++cnt;
	while(!(((*status_ptr) & 0x08) >> 3) && (cnt < timeout)) ++cnt;	


	// If there's a timeout, abort transmission and exit
	if(cnt >= timeout) {
		*(CAN_GNRAL_CMD_REG) = 0x02;
		return CAN_TX_TIMEOUT;
	}

	// Otherwise, everything's ok
	return CAN_OK;

}

// Function to receive a message in polling mode
int receiveMsg(RXMsgHandler* rx_handl, uint32_t timeout) {

	/* Check the status register and the counter, exit the loop if there's currently a message
	 * being received or if the counter has received its max value (timeout reached)
	 */
	uint32_t cnt = 0;
	volatile uint32_t* status_ptr = CAN_GNRAL_STATUS_REG;
	while(!((*status_ptr) & 0x01) && (cnt < timeout)) ++cnt;		// Check whether we've received a message or not

	// If we have a timeout, exit with error...
	if (cnt == timeout)
		return CAN_ID_NOT_ACCEPTED;
	// ... otherwise, save into the struct data the ID and the buffer and release it
	else {

		volatile uint8_t can_mode = (*(CAN_GNRAL_CLKDIV_REG) & (1 << 7)) >> 7;

		if(!can_mode) {									// If we're in BasiCAN Mode
			(*rx_handl).DLC = *(CAN_BASIC_RXB1_REG) & 0x0F;				// Extract the DLC field
			(*rx_handl).RTR = (*(CAN_BASIC_RXB1_REG) & 0x10) >> 4;			// Extract the RTR field
	
			uint32_t tmp_id = (*(CAN_BASIC_RXB1_REG) & 0xE0) >> 5;			// Extract the ID field
			tmp_id += *(CAN_BASIC_RXB0_REG) << 3;
			(*rx_handl).ID = tmp_id;

			(*rx_handl).RXBuf[0] = *(CAN_BASIC_RXB2_REG);				// RX Buffer 1
			(*rx_handl).RXBuf[1] = *(CAN_BASIC_RXB3_REG);				// RX Buffer 2
			(*rx_handl).RXBuf[2] = *(CAN_BASIC_RXB4_REG);				// RX Buffer 3
			(*rx_handl).RXBuf[3] = *(CAN_BASIC_RXB5_REG);				// RX Buffer 4
			(*rx_handl).RXBuf[4] = *(CAN_BASIC_RXB6_REG);				// RX Buffer 5
			(*rx_handl).RXBuf[5] = *(CAN_BASIC_RXB7_REG);				// RX Buffer 6
			(*rx_handl).RXBuf[6] = *(CAN_BASIC_RXB8_REG);				// RX Buffer 7
			(*rx_handl).RXBuf[7] = *(CAN_BASIC_RXB9_REG);				// RX Buffer 8
	
		}
		else {										// Else, if in PeliCAN Mode
			(*rx_handl).FF = (*(CAN_EXTND_TRX_FRINF_REG) & (1 << 7)) >> 7;		// Extract FF, RTR and DLC
			(*rx_handl).RTR = (*(CAN_EXTND_TRX_FRINF_REG) & (1 << 6)) >> 6;
			(*rx_handl).DLC = *(CAN_EXTND_TRX_FRINF_REG) & 0x0F;
			uint32_t tmp_id = (*(CAN_EXTND_TRXID1_REG)) << 21;			// Begin to extract ID
			
			if((*rx_handl).FF) {							// If EFF
				tmp_id |= (*(CAN_EXTND_TRXIDE2_REG)) << 13;			// Complete ID extraction
				tmp_id |= (*(CAN_EXTND_TRXIDE3_REG)) << 5;
				tmp_id |= (*(CAN_EXTND_TRXIDE4_REG) & 0xF8) >> 3;
				(*rx_handl).ID = tmp_id;
			
				(*rx_handl).RXBuf[0] = *(CAN_EXTND_TRXBE1_REG);			// Write received data in rx_handl
				(*rx_handl).RXBuf[1] = *(CAN_EXTND_TRXBE2_REG);
				(*rx_handl).RXBuf[2] = *(CAN_EXTND_TRXBE3_REG);
				(*rx_handl).RXBuf[3] = *(CAN_EXTND_TRXBE4_REG);
				(*rx_handl).RXBuf[4] = *(CAN_EXTND_TRXBE5_REG);
				(*rx_handl).RXBuf[5] = *(CAN_EXTND_TRXBE6_REG);
				(*rx_handl).RXBuf[6] = *(CAN_EXTND_TRXBE7_REG);
				(*rx_handl).RXBuf[7] = *(CAN_EXTND_TRXBE8_REG);
			}
			else {									// If SFF
				tmp_id |= (*(CAN_EXTND_TRXIDS2_REG) & 0xE0) << 13;		// Complete ID extraction
				(*rx_handl).ID = tmp_id;
			
				(*rx_handl).RXBuf[0] = *(CAN_EXTND_TRXBS1_REG);			// Write received data in rx_handl
				(*rx_handl).RXBuf[1] = *(CAN_EXTND_TRXBS2_REG);
				(*rx_handl).RXBuf[2] = *(CAN_EXTND_TRXBS3_REG);
				(*rx_handl).RXBuf[3] = *(CAN_EXTND_TRXBS4_REG);
				(*rx_handl).RXBuf[4] = *(CAN_EXTND_TRXBS5_REG);
				(*rx_handl).RXBuf[5] = *(CAN_EXTND_TRXBS6_REG);
				(*rx_handl).RXBuf[6] = *(CAN_EXTND_TRXBS7_REG);
				(*rx_handl).RXBuf[7] = *(CAN_EXTND_TRXBS8_REG);
			}

		}

		*(CAN_GNRAL_CMD_REG) = 0x04;				// Tell the CAN controller that the msg has been read
		return CAN_OK;
	}

}

// Transmit and receive a message concurrently in Self Test Mode
int selfTxRx(TXMsgHandler* tx_handl, RXMsgHandler* rx_handl, uint8_t single_shot, uint8_t auto_clean) {
	// TX Frame Information Regsiter holds the DLC in its 4 LSBs and the RTR and FF in the 6th/7th bits
        uint8_t tx_frame_info = (*tx_handl).DLC;
        tx_frame_info += ((*tx_handl).RTR & 0x01) << 6;
        tx_frame_info += ((*tx_handl).FF & 0x01) << 7;

        *(CAN_EXTND_TRX_FRINF_REG) = tx_frame_info;

        // Now write Identifier registers depending whether we've a Standard Frame Format (SFF) or Extended Frame Format (EFF)
        *(CAN_EXTND_TRXID1_REG) = ((*tx_handl).ID & 0x1FE00000) >> 21;

        if((*tx_handl).FF & 0x01) { // If we've EFF
        	*(CAN_EXTND_TRXIDE2_REG) = ((*tx_handl).ID & 0x001FE000) >> 13;
            *(CAN_EXTND_TRXIDE3_REG) = ((*tx_handl).ID & 0x00001FE0) >> 5;
            uint8_t trxide4 = 0x00;
            trxide4 |= ((*tx_handl).RTR & 0x01) << 2;
            trxide4 |= ((*tx_handl).ID & 0x1F) << 3;
            *(CAN_EXTND_TRXIDE4_REG) = trxide4;
            *(CAN_EXTND_TRXBE1_REG) = (*tx_handl).TXBuf[0];
            *(CAN_EXTND_TRXBE2_REG) = (*tx_handl).TXBuf[1];
            *(CAN_EXTND_TRXBE3_REG) = (*tx_handl).TXBuf[2];
            *(CAN_EXTND_TRXBE4_REG) = (*tx_handl).TXBuf[3];
            *(CAN_EXTND_TRXBE5_REG) = (*tx_handl).TXBuf[4];
            *(CAN_EXTND_TRXBE6_REG) = (*tx_handl).TXBuf[5];
            *(CAN_EXTND_TRXBE7_REG) = (*tx_handl).TXBuf[6];
            *(CAN_EXTND_TRXBE8_REG) = (*tx_handl).TXBuf[7];
        }
        else { // If we've SFF
        	uint8_t trxids2 = 0x00;
            trxids2 |= ((*tx_handl).RTR & 0x01) << 4;
            trxids2 |= ((*tx_handl).ID & 0x001C0000) >> 13;
            *(CAN_EXTND_TRXIDS2_REG) = trxids2 ;
            *(CAN_EXTND_TRXBS1_REG) = (*tx_handl).TXBuf[0];
            *(CAN_EXTND_TRXBS2_REG) = (*tx_handl).TXBuf[1];
            *(CAN_EXTND_TRXBS3_REG) = (*tx_handl).TXBuf[2];
            *(CAN_EXTND_TRXBS4_REG) = (*tx_handl).TXBuf[3];
            *(CAN_EXTND_TRXBS5_REG) = (*tx_handl).TXBuf[4];
            *(CAN_EXTND_TRXBS6_REG) = (*tx_handl).TXBuf[5];
            *(CAN_EXTND_TRXBS7_REG) = (*tx_handl).TXBuf[6];
            *(CAN_EXTND_TRXBS8_REG) = (*tx_handl).TXBuf[7];
        }
        // Self TxRX request
	if(single_shot) {
		*(CAN_GNRAL_CMD_REG) = 0x12;
	}
	else {
	        *(CAN_GNRAL_CMD_REG) = 0x10;
	}
        volatile uint32_t* status_ptr = CAN_GNRAL_STATUS_REG;

        // Wait for SOT (Start of Transmission)
        while(!((*status_ptr & 0x20) >> 5));

        // Once the peripheral has started the transmission, wait for it to finish
        while((!(((*status_ptr) & 0x08) >> 3) || ((*status_ptr) & 0x40) >> 6));

	// The transmission has now ended, chech if the peripheral has received its own message
	if((*status_ptr) & 0x01) {
		// Now, save everything in rx_handl
		(*rx_handl).FF = (*(CAN_EXTND_TRX_FRINF_REG) & (1 << 7)) >> 7;          // Extract FF, RTR and DLC
		(*rx_handl).RTR = (*(CAN_EXTND_TRX_FRINF_REG) & (1 << 6)) >> 6;
		(*rx_handl).DLC = *(CAN_EXTND_TRX_FRINF_REG) & 0x0F;
		uint32_t tmp_id = (*(CAN_EXTND_TRXID1_REG)) << 21;                      // Begin to extract ID

		if((*rx_handl).FF) {                                                    // If EFF
			printf("Rx Buffer: EFF\n");
			tmp_id |= (*(CAN_EXTND_TRXIDE2_REG)) << 13;                     // Complete ID extraction
			tmp_id |= (*(CAN_EXTND_TRXIDE3_REG)) << 5;
			tmp_id |= (*(CAN_EXTND_TRXIDE4_REG) & 0xF8) >> 3;
			(*rx_handl).ID = tmp_id;

			(*rx_handl).RXBuf[0] = *(CAN_EXTND_TRXBE1_REG);                 // Write received data in rx_handl
			(*rx_handl).RXBuf[1] = *(CAN_EXTND_TRXBE2_REG);
			(*rx_handl).RXBuf[2] = *(CAN_EXTND_TRXBE3_REG);
			(*rx_handl).RXBuf[3] = *(CAN_EXTND_TRXBE4_REG);
			(*rx_handl).RXBuf[4] = *(CAN_EXTND_TRXBE5_REG);
			(*rx_handl).RXBuf[5] = *(CAN_EXTND_TRXBE6_REG);
			(*rx_handl).RXBuf[6] = *(CAN_EXTND_TRXBE7_REG);
			(*rx_handl).RXBuf[7] = *(CAN_EXTND_TRXBE8_REG);
		}
		else {     
			printf("Rx Buffer: SFF\n");                                                        // If SFF
			tmp_id |= (*(CAN_EXTND_TRXIDS2_REG) & 0xE0) << 13;              // Complete ID extraction
			(*rx_handl).ID = tmp_id;

			(*rx_handl).RXBuf[0] = *(CAN_EXTND_TRXBS1_REG);                 // Write received data in rx_handl
			(*rx_handl).RXBuf[1] = *(CAN_EXTND_TRXBS2_REG);
			(*rx_handl).RXBuf[2] = *(CAN_EXTND_TRXBS3_REG);
			(*rx_handl).RXBuf[3] = *(CAN_EXTND_TRXBS4_REG);
			(*rx_handl).RXBuf[4] = *(CAN_EXTND_TRXBS5_REG);
			(*rx_handl).RXBuf[5] = *(CAN_EXTND_TRXBS6_REG);
			(*rx_handl).RXBuf[6] = *(CAN_EXTND_TRXBS7_REG);
			(*rx_handl).RXBuf[7] = *(CAN_EXTND_TRXBS8_REG);
		}
		*(CAN_GNRAL_CMD_REG) = (auto_clean << 2);
	}
	
	return CAN_OK;
}

