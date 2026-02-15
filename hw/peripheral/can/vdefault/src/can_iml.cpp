// Copyright (c) 2025 Cadence Design Systems. All rights reserved, worldwide.
//         _
//       c a d e n c e
//
// Author: Cristopher Villegas / ernesto@cadence.com
//
#include "can_iml.h"

using namespace sc_core;

can_iml::can_iml(const sc_module_name nm, can_register_bank* reg_bank): sc_module(nm)
    ,reset_n("reset_n")
    ,self_rx_request("self_rx_request")
    ,release_buffer("release_buffer")
    ,single_shot_tx("single_shot_tx")
    ,tx_request("tx_request")
    ,irq("irq")
{
    regs = new can_register_bank("iml_regs");
    regs = reg_bank;
    ram  = new sc_uint<8> [64];

    SC_THREAD(reset_thread);
    sensitive << reset_n;
}

can_iml::~can_iml() {
    delete [] ram;
}

// Reset thread
void can_iml::reset_thread() {
    for(;;) {
        reset_all();
        wait();
    }
}

// Reset thread
void can_iml::tx_data_full() {
    tx_buf_full = (dlc == data_cnt) & (dlc != 0);
    regs->status[2] = !tx_buf_full;
}

void can_iml::reset_all() {
    // Control registers
    regs->reset_mode = 0b1;
    regs->modes[3] = 0b000;

    // Status
    regs->status[0] = 0b0;
    regs->status[2] = 0b1;
    regs->status[4] = 0b1;
    regs->status[5] = 0b1;

    // Interrupt
    regs->bus_error_int           = 0b0;        // IR7
    regs->arbitration_lost_int    = 0b0;        // IR6
    regs->error_passive_int       = 0b0;        // IR5
    regs->wake_up_int             = 0b0;        // IR4
    regs->data_overrun_int        = 0b0;        // IR3
    regs->error_int               = 0b0;        // IR2
    regs->transmit_int            = 0b0;        // IR1
    regs->receive_int             = 0b0;        // IR0

    // Transmit Buffer
    regs->tx_id1                  = 0xFF;
    regs->tx_id2                  = 0xFF;
    regs->tx_data[0]              = 0xFF;
    regs->tx_data[1]              = 0xFF;
    regs->tx_data[2]              = 0xFF;
    regs->tx_data[3]              = 0xFF;
    regs->tx_data[4]              = 0xFF;
    regs->tx_data[5]              = 0xFF;
    regs->tx_data[6]              = 0xFF;
    regs->tx_data[7]              = 0xFF;
        
    // Clock divider
    regs->clock_divider           = 0x0;      // Intel 0 // Motorola 05
}

void can_iml::update_cmr_signals() {
    if(regs->mode_pelican) { // Mode PeliCAN
        if (regs->modes[0]) { // LOM
            //single_shot_tx.write(command[4] & command[1]);
            //self_rx_request.write(regs->command[4] & ~static_cast<bool>(regs->command[1]));
        } else if (regs->modes[1]) { // STM
            single_shot_tx.write(static_cast<bool>(regs->command[4]) & static_cast<bool>(regs->command[1]));
            self_rx_request.write(static_cast<bool>(regs->command[4]) & ~static_cast<bool>(regs->command[1]));
        }
        //else
            //bool sst = regs->command[1] & regs->command[0];
            //single_shot_tx.write(sst);
    } /*else { // BasiCAN
        go_to_sleep.write(command[4]);
        clear_data_overrun.write(command[3]);
        release_buffer.write(regs->command[2]);
        abort_tx.write(command[1]);
        tx_request.write(regs->command[0]);
    }*/

    release_buffer.write(false);
    wait(1, SC_NS);
    release_buffer.write(static_cast<bool>(regs->command[2]));
    regs->receive_int = 0b0;
    //wait(1, SC_NS);
    tx_request.write(false);
    tx_request.write(static_cast<bool>(regs->command[0]));
}

void can_iml::update_tx_cmds() {
    regs->command[0] = 0;
    tx_request.write(false);
    if (regs->mode_pelican) {
        regs->command[4] = 0;
        self_rx_request.write(false);
    }
}

void can_iml::clear_irq_reg() {
    regs->bus_error_int           = 0;        // IR7
    regs->arbitration_lost_int    = 0;        // IR6
    regs->error_passive_int       = 0;        // IR5
    regs->wake_up_int             = 0;        // IR4
    regs->data_overrun_int        = 0;        // IR3
    regs->error_int               = 0;        // IR2
    regs->transmit_int            = 0;        // IR1
    update_intr_reg();
}

void can_iml::update_intr_reg() {
    if((regs->int_en[0] & regs->mode_pelican) | (regs->control[0] & (regs->mode_pelican == 0))) irq_reg[0] = regs->receive_int;// regs->receive_int = ~(static_cast<bool>(regs->receive_int)); //& ~info_empty;
    if((regs->int_en[1] & regs->mode_pelican) | (regs->control[1] & (regs->mode_pelican == 0))) irq_reg[1] = regs->error_passive_int;//regs->transmit_int = regs->status[2];
    if((regs->int_en[2] & regs->mode_pelican) | (regs->control[2] & (regs->mode_pelican == 0))) irq_reg[2] = regs->transmit_int;//regs->error_int = regs->status[6] | regs->status[7];
    if((regs->int_en[3] & regs->mode_pelican) | (regs->control[3] & (regs->mode_pelican == 0))) irq_reg[3] = regs->data_overrun_int; //regs->data_overrun_int = regs->status[1];
    //if((regs->int_en[5] & node_error_active & ~node_error_passive) | node_error_passive) regs->error_passive_int = 1;
    if(regs->int_en[5]) irq_reg[5] = regs->error_passive_int; //regs->error_passive_int = 1;
    if(regs->int_en[6]) irq_reg[6] = regs->arbitration_lost_int; //regs->arbitration_lost_int = 1;
    if(regs->int_en[7]) irq_reg[7] = regs->bus_error_int;//regs->bus_error_int = 1;
    update_irq();
}

void can_iml::update_irq() {
    //irq_reg = (regs->arbitration_lost_int, regs->bus_error_int, regs->data_overrun_int, regs->error_int, 0, regs->transmit_int, regs->error_passive_int, regs->receive_int);
    irq.write(irq_reg);
}

void can_iml::write(uint32_t& addr, uint32_t& data_gp) {
    uint32_t reg_addr = addr >> 2;
    sc_uint<8> data = (data_gp & 0xFF000000) >> 24;   // Swapping endianess: Big to little
    std::stringstream ss;
    ss << "Writing 0x" << std::hex << data << " to register: ";
    switch(reg_addr) {
        // Mode, Command, Status, Interrupt registers
        case 0x00:
            // CAN_GNRAL_MODE_REG
            ss << "CAN_GNRAL_MODE_REG";
            //SC_REPORT_INFO("CAN", "CAN_GNRAL_MODE_REG");
            SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
            if (regs->mode_pelican) {
                regs->modes = data.range(4,1);
            } else
                regs->control = data.range(4,1);
            regs->reset_mode = data[0];
            if (data[0]) {
                SC_REPORT_INFO("CAN", "CAN_GNRAL_MODE_REG in Reset_mode");
                reset_all();
                update_irq();
            }
            break;
        case 0x01:
            // CAN_GNRAL_CMD_REG
            regs->command = data.range(4,0);
            update_cmr_signals();
            ss << "CAN_GNRAL_CMD_REG";
            SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
            break;
        case 0x02:
            // CAN_GNRAL_STATUS_REG
            SC_REPORT_INFO("CAN", "CAN_GNRAL_STATUS_REG: Read only"); ss.str(std::string());
            // Read only
            break;
        case 0x03:
            SC_REPORT_INFO("CAN", "CAN_GNRAL_IRQ_REG: Read only"); ss.str(std::string()); // CAN_GNRAL_IRQ_REG
            // Read only
            break;
        // CAN Addressing space in BasicCAN Mode
        // Acceptance Code, Acceptance Mask, Bus Timing0 , Bus Timing1 registers
        case 0x04:
            if(regs->mode_pelican) {
                ss << "CAN_EXTND_IRQEN_REG";
                SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
                regs->int_en = data; // CAN_EXTND_IRQEN_REG
                update_intr_reg();
            } else if (regs->reset_mode) {
                ss << "CAN_BASIC_ACR0_REG";
                SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
                regs->acceptance_code_0 = data; // CAN_BASIC_ACR0_REG
            }
            break;
        case 0x05:
            if(regs->reset_mode) {
                ss << "CAN_BASIC_ACM0_REG";
                SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
                regs->acceptance_mask_0 = data; // CAN_BASIC_ACM0_REG
            }
            break;
        // Bus Timing0, Bus Timing1 registers
        case 0x06:
            if(regs->reset_mode) {
                ss << "CAN_GNRAL_TIM0_REG";
                SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
                regs->bus_timing_0 = data; // CAN_GNRAL_TIM0_REG 
            }
            break;
        case 0x07:
            if(regs->reset_mode) {
                ss << "CAN_GNRAL_TIM1_REG";
                SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
                regs->bus_timing_1 = data; // CAN_GNRAL_TIM1_REG 
            }
            break;     
        // TX registers (ID, RTR, DLC, DATA[0:7])
        case 0x0A:
            // CAN_BASIC_TXB0_REG
            if((regs->reset_mode == 0) && (regs->mode_pelican == 0)) {
                ss << "CAN_BASIC_TXB0_REG";
                SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
                regs->tx_id1 = data;
            } else SC_REPORT_INFO("CAN", "No BasiCAN mode"); ss.str(std::string());
            break;
        case 0x0B:
            // CAN_BASIC_TXB1_REG
            if((regs->reset_mode == 0) && (regs->mode_pelican == 0)) {
                dlc = data.range(3,0);
                data_cnt = 0;
                if (dlc > 8) {
                    SC_REPORT_INFO("CAN", "Data Length Code greater than 8"); ss.str(std::string());
                    sc_assert(false);
                }
                ss << "CAN_BASIC_TXB1_REG";
                SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
                regs->tx_id2 = data;
            } else SC_REPORT_INFO("CAN", "No BasiCAN mode"); ss.str(std::string());
            break;
        case 0x0C:
            // CAN_BASIC_TXB2_REG
            if ((regs->reset_mode == 0) && (regs->mode_pelican == 0)) {
                ss << "CAN_BASIC_TXB1_REG";
                SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
                regs->tx_data[0] = data;
                data_cnt++;
                tx_data_full();
            } else SC_REPORT_INFO("CAN", "No BasiCAN mode"); ss.str(std::string());
            break;
        case 0x0D:
            // CAN_BASIC_TXB3_REG
            if (regs->reset_mode & regs->mode_pelican) {
                ss << "CAN_EXTND_EWLR_REG";
                SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
                regs->error_warning_limit = data; // CAN_EXTND_EWLR_REG
            }
            else if ((regs->reset_mode == 0) & (regs->mode_pelican == 0)) {
                ss << "CAN_BASIC_TXB3_REG";
                SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
                regs->tx_data[1] = data;
                data_cnt++;
                tx_data_full();
            } else SC_REPORT_INFO("CAN", "No mode"); ss.str(std::string());
            break;
        case 0x0E:
            // CAN_BASIC_TXB4_REG
            if (regs->reset_mode && regs->mode_pelican) {
                ss << "CAN_EXTND_RXEC_REG";
                SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
                regs->rx_err_cnt = data; // CAN_EXTND_RXEC_REG
            }
            else if ((regs->reset_mode == 0) && (regs->mode_pelican == 0)) {
                ss << "CAN_BASIC_TXB4_REG";
                SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
                regs->tx_data[2] = data;
                data_cnt++;
                tx_data_full();
            } else SC_REPORT_INFO("CAN", "No mode"); ss.str(std::string());
            break;
        case 0x0F:
            // CAN_BASIC_TXB5_REG
            if ((regs->reset_mode == 0) && (regs->mode_pelican == 0)) {
                ss << "CAN_BASIC_TXB5_REG";
                SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
                regs->tx_data[3] = data;
                data_cnt++;
                tx_data_full();
            }
            else if (regs->reset_mode && regs->mode_pelican) {
                ss << "CAN_EXTND_TXEC_REG";
                SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
                regs->tx_err_cnt = data; // CAN_EXTND_TXEC_REG
            } else SC_REPORT_INFO("CAN", "No mode"); ss.str(std::string());
            break;
        case 0x10:
            // CAN_BASIC_TXB6_REG
            if (regs->reset_mode && regs->mode_pelican) {
                ss << "CAN_EXTND_ACR0_REG";
                SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
                regs->acceptance_code_0 = data; // CAN_EXTND_ACR0_REG
            }
            else if (regs->mode_pelican && regs->status[2]) { // TBS = 1
                ss << "CAN_EXTND_TRX_FRINF_REG";
                SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
                regs->frame_format = data[7];
                regs->tx_frame_info = data; // CAN_EXTND_TRX_FRINF_REG
            }
            else if ((regs->reset_mode == 0) && (regs->mode_pelican == 0)) {
                ss << "CAN_BASIC_TXB6_REG";
                SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
                regs->tx_data[4] = data;
                data_cnt++;
                tx_data_full();
            } else SC_REPORT_INFO("CAN", "No mode"); ss.str(std::string());
            break;
        case 0x11:
            // CAN_BASIC_TXB7_REG
            if (regs->reset_mode && regs->mode_pelican) {
                ss << "CAN_EXTND_ACR1_REG";
                SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
                regs->acceptance_code_1 = data; // CAN_EXTND_ACR1_REG
            }
            else if (regs->mode_pelican && regs->status[2]) {
                ss << "CAN_EXTND_TRXID1_REG";
                SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
                regs->tx_id1 = data; // CAN_EXTND_TRXID1_REG
            }
            else if((regs->reset_mode == 0) && (regs->mode_pelican == 0)) {
                ss << "CAN_BASIC_TXB7_REG";
                SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
                regs->tx_data[5] = data;
                data_cnt++;
                tx_data_full();
            } else SC_REPORT_INFO("CAN", "No mode"); ss.str(std::string());
            break;
        case 0x12:
            // CAN_BASIC_TXB8_REG
            if (regs->reset_mode && regs->mode_pelican) {
                ss << "CAN_EXTND_ACR2_REG";
                SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
                regs->acceptance_code_2 = data; // CAN_EXTND_ACR2_REG
            }
            else if (regs->mode_pelican && regs->status[2]) {
                if(regs->frame_format) {
                    ss << "CAN_EXTND_TRXIDE2_REG";
                    SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
                } else {
                    ss << "CAN_EXTND_TRXIDS2_REG";
                    SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
                }
                regs->tx_id2 = data; // CAN_EXTND_TRXIDE2_REG
            } 
            else if((regs->reset_mode == 0) && (regs->mode_pelican == 0)) {
                ss << "CAN_BASIC_TXB8_REG";
                SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
                regs->tx_data[6] = data;
                data_cnt++;
                tx_data_full();
            } else SC_REPORT_INFO("CAN", "No mode"); ss.str(std::string());
            break;
            // CAN_EXTND_TRXIDS2_REG
        case 0x13:
            // CAN_BASIC_TXB9_REG
            if (regs->reset_mode && regs->mode_pelican) {
                ss << "CAN_EXTND_ACR3_REG";
                SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
                regs->acceptance_code_3 = data; // CAN_EXTND_ACR3_REG
            }
            else if (regs->mode_pelican && regs->status[2]) {
                if(regs->frame_format) {
                    ss << "CAN_EXTND_TRXIDE3_REG";
                    SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
                    regs->tx_id3 = data; // CAN_EXTND_TRXIDE3_REG
                } else {
                    ss << "CAN_EXTND_TRXBS1_REG";
                    SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
                    regs->tx_data[0] = data; // CAN_EXTND_TRXBS1_REG
                }
            }
            else if((regs->reset_mode == 0) && (regs->mode_pelican == 0)) {
                ss << "CAN_BASIC_TXB9_REG";
                SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
                regs->tx_data[7] = data;
                data_cnt++;
                tx_data_full();
            } else SC_REPORT_INFO("CAN", "No mode"); ss.str(std::string());
            break;
        // RX registers (ID, RTR, DLC, DATA[0:7])
        case 0x14:
            if(regs->reset_mode && regs->mode_pelican) {
                ss << "CAN_EXTND_ACM0_REG";
                SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
                regs->acceptance_mask_0 = data; // CAN_EXTND_ACM0_REG
            }
            else if(regs->mode_pelican && regs->status[2]) {
                if(regs->frame_format) {
                    ss << "CAN_EXTND_TRXIDE4_REG";
                    SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
                    regs->tx_id4 = data; // CAN_EXTND_TRXIDE4_REG
                } else {
                    ss << "CAN_EXTND_TRXBS2_REG";
                    SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
                    regs->tx_data[1] = data; // CAN_EXTND_TRXBS2_REG
                }
            } else {
                ss << "CAN_BASIC_RXB0_REG";
                SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
                *regs->rx_id1 = data;
            }
            break;
        case 0x15:
            if(regs->reset_mode && regs->mode_pelican) {
                ss << "CAN_EXTND_ACM1_REG";
                SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
                regs->acceptance_mask_1 = data; // CAN_EXTND_ACM1_REG
            }
            else if (regs->mode_pelican && regs->status[2]) {
                if(regs->frame_format) {
                    ss << "CAN_EXTND_TRXBE1_REG";
                    SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
                    regs->tx_data[0] = data; // CAN_EXTND_TRXBE1_REG
                } else {
                    ss << "CAN_EXTND_TRXBS3_REG";
                    SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
                    regs->tx_data[2] = data; // CAN_EXTND_TRXBS3_REG
                }
            } else {
                ss << "CAN_BASIC_RXB1_REG";
                SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
                *regs->rx_id2 = data;
            }
            break;
        case 0x16:
            if(regs->reset_mode && regs->mode_pelican) {
                ss << "CAN_EXTND_ACM2_REG";
                SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
                regs->acceptance_mask_2 = data; // CAN_EXTND_ACM2_REG
            }
            else if (regs->mode_pelican && regs->status[2]) {
                if(regs->frame_format) {
                    ss << "CAN_EXTND_TRXBE2_REG";
                    SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
                    regs->tx_data[1] = data; // CAN_EXTND_TRXBE2_REG
                } else {
                    ss << "CAN_EXTND_TRXBS4_REG";
                    SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
                    regs->tx_data[3] = data; // CAN_EXTND_TRXBS4_REG
                }
            } else {
                ss << "CAN_BASIC_RXB2_REG";
                SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
                *regs->rx_data = data;
            }
            break;
        case 0x17:
            if(regs->reset_mode && regs->mode_pelican) {
                ss << "CAN_EXTND_ACM3_REG";
                SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
                regs->acceptance_mask_3 = data; // CAN_EXTND_ACM3_REG
            }
            else if (regs->mode_pelican && regs->status[2]) {
                if(regs->frame_format) {
                    ss << "CAN_EXTND_TRXBE3_REG";
                    SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
                    regs->tx_data[2] = data; // CAN_EXTND_TRXBE3_REG
                } else {
                    ss << "CAN_EXTND_TRXBS5_REG";
                    SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
                    regs->tx_data[4] = data; // CAN_EXTND_TRXBS5_REG
                }
            } else {
                ss << "CAN_BASIC_RXB3_REG";
                SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
                *(regs->rx_data+1) = data;
            }
            break;     
        case 0x18:
            if (regs->mode_pelican & regs->status[2]) {
                if(regs->frame_format) {
                    ss << "CAN_EXTND_TRXBE4_REG";
                    SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
                    regs->tx_data[3] = data; // CAN_EXTND_TRXBE4_REG
                } else {
                    ss << "CAN_EXTND_TRXBS6_REG";
                    SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
                    regs->tx_data[5] = data; // CAN_EXTND_TRXBS6_REG
                }
            } else {
                ss << "CAN_BASIC_RXB4_REG";
                SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
                *(regs->rx_data+2) = data;
            }
            break;
        case 0x19:
            if (regs->mode_pelican & regs->status[2]) {
                if(regs->frame_format) {
                    ss << "CAN_EXTND_TRXBE5_REG";
                    SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
                    regs->tx_data[4] = data; // CAN_EXTND_TRXBE5_REG
                } else {
                    ss << "CAN_EXTND_TRXBS7_REG";
                    SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
                    regs->tx_data[6] = data; // CAN_EXTND_TRXBS7_REG
                }
            } else {
                ss << "CAN_BASIC_RXB5_REG";
                SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
                *(regs->rx_data+3) = data;
            }
            break;
        case 0x1A:
            if (regs->mode_pelican & regs->status[2]) {
                if(regs->frame_format) {
                    ss << "CAN_EXTND_TRXBE6_REG";
                    SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
                    regs->tx_data[5] = data; // CAN_EXTND_TRXBE6_REG
                } else {
                    ss << "CAN_EXTND_TRXBS8_REG";
                    SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
                    regs->tx_data[7] = data; // CAN_EXTND_TRXBS8_REG
                }
            } else {
                ss << "CAN_BASIC_RXB6_REG";
                SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
                *(regs->rx_data+4) = data;
            }
            break;
        case 0x1B:
            if (regs->mode_pelican & regs->status[2]) {
                ss << "CAN_EXTND_TRXBE7_REG";
                SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
                regs->tx_data[6] = data; // CAN_EXTND_TRXBE7_REG
            } else {
                ss << "CAN_BASIC_RXB7_REG";
                SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
                *(regs->rx_data+5) = data;
            }
            break;
        case 0x1C:
            if (regs->mode_pelican & regs->status[2]) {
                ss << "CAN_EXTND_TRXBE8_REG";
                SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
                regs->tx_data[7] = data; // CAN_EXTND_TRXBE8_REG
            } else {
                ss << "CAN_BASIC_RXB8_REG";
                SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
                *(regs->rx_data+6) = data;
            }
            break;
        case 0x1D:
            if(!regs->mode_pelican) {
                ss << "CAN_BASIC_RXB9_REG";
                SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
                *(regs->rx_data+7) = data;
            } else SC_REPORT_INFO("CAN", "No BasiCAN mode"); ss.str(std::string());
            break;
        case 0x1E:
            if(regs->mode_pelican) {
                ss << "CAN_EXTND_RXBSA_REG";
                SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
                regs->rx_buf_start_addr = data;
            } else SC_REPORT_INFO("CAN", "No BasiCAN mode"); ss.str(std::string());
            break;
        case 0x1F:
            ss << "CAN_GNRAL_CLKDIV_REG";
            SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
            regs->clock_divider = data & 0x8; // CAN_GNRAL_CLKDIV_REG - BIT 4 always 0
            if(regs->reset_mode) {
                regs->clock_off    = data[3];
                regs->rx_int_en    = data[5];
                regs->cbp          = data[6];
                regs->mode_pelican = data[7];
            }
            break;
        default:
            SC_REPORT_INFO("CAN", "Nothing to do"); ss.str(std::string());
            // Nothing to do
            // CAN_EXTND_FIFOADDR_REG 0x020
            // CAN_EXTND_TXADDR_REG 0x60
            // CAN_EXTND_RAMF1_REG 0x6D
            // CAN_EXTND_RAMF2_REG 0x6E
            // CAN_EXTND_RAMF3_REG 0x6F
            //if ((regs->reset_mode)&& (reg_addr>0x19) && (reg_addr<0x70))
            //    ram[reg_addr-0x20] = data;
            break;
    }
}

sc_uint<8> can_iml::read(uint32_t& addr) {
    uint32_t reg_addr = addr >> 2;
    sc_uint<8> data = 0;
    std::stringstream ss;
    ss << "Reading register ";
    switch(reg_addr) {
        // Mode, Command, Status, Interrupt registers
        case 0x00:
            if (regs->mode_pelican)
                data = (1, regs->modes, regs->reset_mode);
            else
                data = (regs->control, regs->reset_mode); // CAN_GNRAL_MODE_REG
            ss << "CAN_GNRAL_MODE_REG: 0x" << std::hex << data;
            SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
            break;
        case 0x01:
            if(regs->mode_pelican) data = 0x0; // CAN_GNRAL_CMD_REG
            else data = 0xFF;
            ss << "CAN_GNRAL_CMD_REG: 0x" << std::hex << data;
            SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
            break;
        case 0x02:
            data = regs->status; // CAN_GNRAL_STATUS_REG
            ss << "CAN_GNRAL_STATUS_REG: 0x" << std::hex << data;
            SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
            break;
        case 0x03:
            if(regs->mode_pelican) data = irq_reg; // CAN_GNRAL_IRQ_REG
            else data = (0x7, irq_reg.range(4,0));
            ss << "CAN_GNRAL_IRQ_REG: 0x" << std::hex << data;
            SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
            clear_irq_reg();
            break;
        // CAN Addressing space in BasiCAN Mode
        // Acceptance Code, Acceptance Mask, Bus Timing0 , Bus Timing1 registers
        case 0x04:
            if(regs->mode_pelican) {
                data = regs->int_en; // CAN_EXTND_IRQEN_REG
                ss << "CAN_EXTND_IRQEN_REG: 0x" << std::hex << data;
                SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
            }
            else if(regs->reset_mode) {
                data = regs->acceptance_code_0; // CAN_BASIC_ACR0_REG
                ss << "CAN_BASIC_ACR0_REG: 0x" << std::hex << data;
                SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
            }
            else {
                data = 0xFF;
                ss << "DEFAULT: 0x" << std::hex << data;
                SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
            }
            break;
        case 0x05:
            if(regs->mode_pelican) {
                data = 0x00;
                ss << "DEFAULT: 0x" << std::hex << data;
                SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
            } else if(regs->reset_mode) {
                data = regs->acceptance_code_0; // CAN_BASIC_ACM0_REG
                ss << "CAN_BASIC_ACM0_REG: 0x" << std::hex << data;
                SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
            } else {
                data = 0xFF;
                ss << "DEFAULT: 0x" << std::hex << data;
                SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
            }
            break;
        // Bus Timing0, Bus Timing1 registers
        case 0x06:
            if(regs->mode_pelican | regs->reset_mode)
                data = regs->bus_timing_0; // CAN_GNRAL_TIM0_REG 
            else 
                data = 0xFF;
            ss << "CAN_GNRAL_TIM0_REG: 0x" << std::hex << data;
            SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
            break;
        case 0x07:
            if(regs->mode_pelican | regs->reset_mode)
                data = regs->bus_timing_1; // CAN_GNRAL_TIM1_REG 
            else
                data = 0xFF;
            ss << "CAN_GNRAL_TIM1_REG: 0x" << std::hex << data;
            SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
            break;
        // TX registers (ID, RTR, DLC, DATA[0:7])
        case 0x0A:
            if(regs->mode_pelican)
                data = 0x00;
            else if(regs->reset_mode)
                data = 0xFF;
            else
                data = regs->tx_id1; // CAN_BASIC_TXB0_REG
            ss << "CAN_BASIC_TXB0_REG: 0x" << std::hex << data;
            SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
            break;
        case 0x0B:
            if((regs->mode_pelican == 0))
                if(regs->reset_mode) {
                    data = 0xFF;
                    SC_REPORT_INFO("CAN", "DEFAULT: 0xFF");
                }
                else {
                    data = regs->tx_id2; // CAN_BASIC_TXB1_REG
                    ss << "CAN_BASIC_TXB1_REG: 0x" << std::hex << data;
                    SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
                }
            else {
                data = regs->arbitration_lost_capture; // CAN_EXTND_ALC_REG
                ss << "CAN_EXTND_ALC_REG: 0x" << std::hex << data;
                SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
            }
            break;
        case 0x0C:
            if((regs->mode_pelican == 0))
                if(regs->reset_mode) {
                    data = 0xFF;
                    SC_REPORT_INFO("CAN", "DEFAULT: 0xFF");
                }
                else {
                    data = regs->tx_data[0]; // CAN_BASIC_TXB2_REG
                    ss << "CAN_BASIC_TXB2_REG: 0x" << std::hex << data;
                    SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
                }
            else {
                data = regs->error_code_capture; // CAN_EXTND_ECC_REG
                ss << "CAN_EXTND_ECC_REG: 0x" << std::hex << data;
                SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
            }
            break;
        case 0x0D:
            if((regs->mode_pelican == 0))
                if(regs->reset_mode) {
                    data = 0xFF;
                    SC_REPORT_INFO("CAN", "DEFAULT: 0xFF");
                }
                else {
                    data = regs->tx_data[1]; // CAN_BASIC_TXB3_REG
                    ss << "CAN_BASIC_TXB3_REG: 0x" << std::hex << data;
                    SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
                }
            else {
                data = regs->error_warning_limit; // CAN_EXTND_EWLR_REG
                ss << "CAN_EXTND_EWLR_REG: 0x" << std::hex << data;
                SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
            }
            break;
        case 0x0E:
            if((regs->mode_pelican == 0))
                if(regs->reset_mode) {
                    data = 0xFF;
                    SC_REPORT_INFO("CAN", "RESET_MODE: 0xFF");
                }
                else {
                    data = regs->tx_data[2]; // CAN_BASIC_TXB4_REG
                    ss << "CAN_BASIC_TXB4_REG: 0x" << std::hex << data;
                    SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
                }
            else {
                data = regs->rx_err_cnt; // CAN_EXTND_RXEC_REG
                ss << "CAN_EXTND_RXEC_REG: 0x" << std::hex << data;
                SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
            }
            break;
        case 0x0F:
            if((regs->mode_pelican == 0))
                if(regs->reset_mode) {
                    data = 0xFF;
                    SC_REPORT_INFO("CAN", "RESET_MODE: 0xFF");
                }
                else {
                    data = regs->tx_data[3]; // CAN_BASIC_TXB5_REG
                    ss << "CAN_BASIC_TXB5_REG: 0x" << std::hex << data;
                    SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
                }
            else {
                data = regs->tx_err_cnt; // CAN_EXTND_TXEC_REG
                ss << "CAN_EXTND_TXEC_REG: 0x" << std::hex << data;
                SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
            }
            break;
        case 0x10:
            if((regs->mode_pelican == 0))
                if(regs->reset_mode) {
                    data = 0xFF;
                    SC_REPORT_INFO("CAN", "RESET_MODE: 0xFF");
                } else {
                    data = regs->tx_data[4]; // CAN_BASIC_TXB6_REG
                    ss << "CAN_BASIC_TXB6_REG: 0x" << std::hex << data;
                    SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
                }
            else {
                if(regs->reset_mode) {
                    data = regs->acceptance_code_0; // CAN_EXTND_ACR0_REG
                    ss << "CAN_EXTND_ACR0_REG: 0x" << std::hex << data;
                    SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
                } else {
                    data = *regs->rx_frame_info; // CAN_EXTND_TRX_FRINF_REG
                    ss << "CAN_EXTND_TRX_FRINF_REG: 0x" << std::hex << data;
                    SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
                }
            }
            break;
        case 0x11:
            if((regs->mode_pelican == 0))
                if(regs->reset_mode) {
                    data = 0xFF;
                    SC_REPORT_INFO("CAN", "RESET_MODE: 0xFF");
                }
                else {
                    data = regs->tx_data[5]; // CAN_BASIC_TXB7_REG
                    ss << "CAN_BASIC_TXB7_REG: 0x" << std::hex << data;
                    SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
                }
            else {
                if(regs->reset_mode) {
                    data = regs->acceptance_code_1; // CAN_EXTND_ACR1_REG
                    ss << "CAN_EXTND_ACR1_REG: 0x" << std::hex << data;
                    SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
                } else {
                    data = *regs->rx_id1; // CAN_EXTND_TRXID1_REG
                    ss << "CAN_EXTND_TRXID1_REG: 0x" << std::hex << data;
                    SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
                }
            }
            break;
        case 0x12:
            // CAN_BASIC_TXB8_REG
            if((regs->mode_pelican == 0))
                if(regs->reset_mode) {
                    data = 0xFF;
                    SC_REPORT_INFO("CAN", "RESET_MODE: 0xFF");
                }
                else {
                    data = regs->tx_data[6];
                    ss << "CAN_BASIC_TXB8_REG: 0x" << std::hex << data;
                    SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
                }
            else {
                if(regs->reset_mode) {
                    data = regs->acceptance_code_2; // CAN_EXTND_ACR2_REG
                    ss << "CAN_EXTND_ACR2_REG: 0x" << std::hex << data;
                    SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
                } else {
                    if (regs->frame_format) {
                        data = *regs->rx_id1; // CAN_EXTND_TRXIDE2_REG
                        ss << "CAN_EXTND_TRXIDE2_REG: 0x" << std::hex << data;
                        SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
                    } else {
                        data = *regs->rx_id2; // CAN_EXTND_TRXIDS2_REG
                        ss << "CAN_EXTND_TRXIDS2_REG: 0x" << std::hex << data;
                        SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
                    }
                }
            }
            break;
        case 0x13:
            if((regs->mode_pelican == 0)) {
                if(regs->reset_mode) {
                    data = 0xFF;
                    ss << "RESET_MODE: 0x" << std::hex << data;
                    SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
                }
                else {
                    data = regs->tx_data[7]; // CAN_BASIC_TXB9_REG
                    ss << "CAN_BASIC_TXB9_REG: 0x" << std::hex << data;
                    SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
                }
            } else {
                if(regs->reset_mode) {
                    data = regs->acceptance_code_3; // CAN_EXTND_ACR3_REG
                    ss << "CAN_EXTND_ACR3_REG: 0x" << std::hex << data;
                    SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
                } else {
                    if (regs->frame_format) {
                        data = *regs->rx_id3; // CAN_EXTND_TRXIDE3_REG
                        ss << "CAN_EXTND_TRXIDE3_REG: 0x" << std::hex << data;
                        SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
                    } else {
                        data = *regs->rx_data; // CAN_EXTND_TRXBS1_REG
                        ss << "CAN_EXTND_TRXBS1_REG: 0x" << std::hex << data;
                        SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
                    }
                }
            }
            break;
        case 0x14:
            if((regs->mode_pelican == 0)) {
                data = *regs->rx_id1;
                ss << "CAN_BASIC_RXB0_REG: 0x" << std::hex << data;
                SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
            } else {
                if(regs->reset_mode) {
                    data = regs->acceptance_mask_0; // CAN_EXTND_ACM0_REG
                    ss << "CAN_EXTND_ACM0_REG: 0x" << std::hex << data;
                    SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
                } else {
                    if (regs->frame_format) {
                        data = *regs->rx_id4; // CAN_EXTND_TRXIDE4_REG
                        ss << "CAN_EXTND_TRXIDE4_REG: 0x" << std::hex << data;
                        SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
                    } else {
                        data = *(regs->rx_data+1); // CAN_EXTND_TRXBS2_REG
                        ss << "CAN_EXTND_TRXBS2_REG: 0x" << std::hex << data;
                        SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
                    }
                }
            }
            break;
        case 0x15:
            if((regs->mode_pelican == 0)) {
                data = *regs->rx_id2;
                ss << "CAN_BASIC_RXB1_REG: 0x" << std::hex << data;
                SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
            } else {
                if(regs->reset_mode) {
                    data = regs->acceptance_mask_1; // CAN_EXTND_ACM1_REG
                    ss << "CAN_EXTND_ACM1_REG: 0x" << std::hex << data;
                    SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
                } else {
                    if (regs->frame_format) {
                        data = *regs->rx_data; // CAN_EXTND_TRXBE1_REG
                        ss << "CAN_EXTND_TRXBE1_REG: 0x" << std::hex << data;
                        SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
                    } else {
                        data = *(regs->rx_data+2); // CAN_EXTND_TRXBS3_REG
                        ss << "CAN_EXTND_TRXBS3_REG: 0x" << std::hex << data;
                        SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
                    }
                }
            }
            break;
        case 0x16:
            if((regs->mode_pelican == 0)) {
                data = *regs->rx_data;
                ss << "CAN_BASIC_RXB2_REG: 0x" << std::hex << data;
                SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
            } else {
                if(regs->reset_mode) { 
                    data = regs->acceptance_mask_2; // CAN_EXTND_ACM2_REG
                    ss << "CAN_EXTND_ACM2_REG: 0x" << std::hex << data;
                    SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
                } else {
                    if (regs->frame_format) {
                        data = *(regs->rx_data+1); // CAN_EXTND_TRXBE2_REG
                        ss << "CAN_EXTND_TRXBE2_REG: 0x" << std::hex << data;
                        SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
                    } else {
                        data = *(regs->rx_data+3); // CAN_EXTND_TRXBS4_REG
                        ss << "CAN_EXTND_TRXBS4_REG: 0x" << std::hex << data<< endl;
                        SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
                    }
                }
            }
            break;
        case 0x17:
            if((regs->mode_pelican == 0)) {
                data = *(regs->rx_data+1);
                ss << "CAN_BASIC_RXB3_REG: 0x" << std::hex << data;
                SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
            } else {
                if(regs->reset_mode) { 
                    data = regs->acceptance_mask_3; // CAN_EXTND_ACM3_REG
                    ss << "CAN_EXTND_ACM3_REG: 0x" << std::hex << data;
                    SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
                } else {
                    if (regs->frame_format) {
                        data = *(regs->rx_data+2); // CAN_EXTND_TRXBE3_REG
                        ss << "CAN_EXTND_TRXBE3_REG: 0x" << std::hex << data;
                        SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
                    } else {
                        data = *(regs->rx_data+4); // CAN_EXTND_TRXBS5_REG
                        ss << "CAN_EXTND_TRXBS5_REG: 0x" << std::hex << data;
                        SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
                    }
                }
            }
            break;
        case 0x18:
            if((regs->mode_pelican == 0)) {
                data = *(regs->rx_data+2);
                ss << "CAN_BASIC_RXB4_REG: 0x" << std::hex << data;
                SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
            } else {
                if(regs->reset_mode)
                    data = 0x0;
                else {
                    if (regs->frame_format) {
                        data = *(regs->rx_data+3); // CAN_EXTND_TRXBE4_REG
                        ss << "CAN_EXTND_TRXBE4_REG: 0x" << std::hex << data;
                        SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
                    } else {
                        data = *(regs->rx_data+5); // CAN_EXTND_TRXBS6_REG
                        ss << "CAN_EXTND_TRXBS6_REG: 0x" << std::hex << data;
                        SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
                    }
                }
            }
            break;
        case 0x19:
            if((regs->mode_pelican == 0)) {
                data = *(regs->rx_data+3);
                ss << "CAN_BASIC_RXB5_REG: 0x" << std::hex << data;
                SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
            } else {
                if(regs->reset_mode)
                    data = 0x0;
                else {
                    if (regs->frame_format) {
                        data = *(regs->rx_data+4); // CAN_EXTND_TRXBE5_REG
                        ss << "CAN_EXTND_TRXBE5_REG: 0x" << std::hex << data;
                        SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
                    } else {
                        data = *(regs->rx_data+6); // CAN_EXTND_TRXBS7_REG
                        ss << "CAN_EXTND_TRXBS7_REG: 0x" << std::hex << data;
                        SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
                    }
                }
            }
            break;
        case 0x1A:
            if((regs->mode_pelican == 0)) {
                data = *(regs->rx_data+4);
                ss << "CAN_BASIC_RXB6_REG: 0x" << std::hex << data;
                SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
            } else {
                if(regs->reset_mode)
                    data = 0x0;
                else {
                    if (regs->frame_format) {
                        data = *(regs->rx_data+5); // CAN_EXTND_TRXBE6_REG
                        ss << "CAN_EXTND_TRXBE6_REG: 0x" << std::hex << data;
                        SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
                    } else {
                        data = *(regs->rx_data+7); // CAN_EXTND_TRXBS8_REG
                        ss << "CAN_EXTND_TRXBS8_REG: 0x" << std::hex << data<< endl;
                        SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
                    }
                }
            }
            break;
        case 0x1B:
            if((regs->mode_pelican == 0)) {
                data = *(regs->rx_data+5);
                ss << "CAN_BASIC_RXB7_REG: 0x" << std::hex << data;
                SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
            } else {
                if(regs->reset_mode)
                    data = 0x0;
                else {
                    if (regs->frame_format) {
                        data = *(regs->rx_data+6); // CAN_EXTND_TRXBE7_REG
                        ss << "CAN_EXTND_TRXBE7_REG: 0x" << std::hex << data;
                        SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
                    } else {
                        data = 0x0;
                        ss << "FIFO ADDR: 0x" << std::hex << data;
                        SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
                    }
                }
            }
            break;
        case 0x1C:
            if((regs->mode_pelican == 0)) {
                data = *(regs->rx_data+6);
                ss << "CAN_BASIC_RXB8_REG: 0x" << std::hex << data;
                SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
            } else {
                if(regs->reset_mode)
                    data = 0x0;
                else {
                    if (regs->frame_format) {
                        data = *(regs->rx_data+7); // CAN_EXTND_TRXBE8_REG
                        ss << "CAN_EXTND_TRXBE8_REG: 0x" << std::hex << data;
                        SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
                    } else {
                        data = 0x0;
                        ss << "FIFO ADDR: 0x" << std::hex << data;
                        SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
                    }
                }
            }
            break;
        case 0x1D:
            if((regs->mode_pelican == 0)) {
                data = *(regs->rx_data+7);
                ss << "CAN_BASIC_RXB9_REG: 0x" << std::hex << data;
                SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
            } else {
                data = regs->rx_msg_cnt;// CAN_EXTND_RXMSGCNT_REG
                ss << "CAN_EXTND_RXMSGCNT_REG: 0x" << std::hex << data;
                SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
            }
            break;
        case 0x1E:
            if(regs->mode_pelican) {
                data = regs->rx_buf_start_addr;
                ss << "CAN_EXTND_RXBSA_REG: 0x" << std::hex << data;
                SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
            } else {
                data = 0xFF;
                SC_REPORT_INFO("CAN", "CAN_EXTND_RXBSA_REG: 0xFF");
            }
            break;
        case 0x1F:
            data = (regs->mode_pelican, regs->cbp, regs->rx_int_en, 0, regs->clock_off, regs->clock_divider); // CAN_GNRAL_CLKDIV_REG
            ss << "CAN_GNRAL_CLKDIV_REG: 0x" << std::hex << data;
            SC_REPORT_INFO("CAN", ss.str().c_str()); ss.str(std::string());
            break;
        default:
            SC_REPORT_INFO("CAN", "Default read");
            // CAN_EXTND_FIFOADDR_REG 0x20
            // CAN_EXTND_TXADDR_REG 0x60
            // CAN_EXTND_RAMF1_REG 0x6D
            // CAN_EXTND_RAMF2_REG 0x6E
            // CAN_EXTND_RAMF3_REG 0x6F
            //if ((regs->reset_mode) && (reg_addr>0x19) && (reg_addr<0x70))
            //    data = ram[reg_addr-0x20];
            break;
    }
    return data;
}