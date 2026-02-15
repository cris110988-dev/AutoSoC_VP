// Copyright (c) 2025 Cadence Design Systems. All rights reserved, worldwide.
//         _
//       c a d e n c e
//
// Author: Cristopher Villegas / ernesto@cadence.com
//

#include "can_bsp.h"

using namespace sc_core;

can_bsp::can_bsp(const sc_module_name nm, can_register_bank* reg_bank): sc_module(nm)
    ,self_rx_request("self_rx_request")
    ,single_shot_tx("single_shot_tx")
    ,tx_request("tx_request")
    ,tx_successful("tx_successful")
    ,bus_off_on("bus_off_on")
    ,tx("tx")
    ,rx_fifo_p("rx_fifo_p")
{
    regs = new can_register_bank("bsp_regs");
    regs = reg_bank;

    SC_THREAD(tx_process);
    sensitive << self_rx_request << single_shot_tx << tx_request;
}

can_bsp::~can_bsp() {
}

void can_bsp::tx_process() {
    for(;;) {
        if (regs->reset_mode == 0) {
            if(regs->modes[0]) { // No Acknowledge required
                SC_REPORT_INFO("CAN_BSP", "Mode 1: LOM");
                regs->status[0] = 0;
                regs->status[3] = 0;
                regs->status[5] = 1;
                transmit_data();
                //wait(SC_ZERO_TIME);
                regs->status[0] = 1;
                regs->status[3] = 1;
                regs->status[5] = 0;
            } else if (regs->modes[1]) { // Acknowledge required
                SC_REPORT_INFO("CAN_BSP", "Mode 2: STM");
                transmit_data();
                //wait(SC_ZERO_TIME);
                regs->status[3] = 1;
            } else SC_REPORT_INFO("CAN_BSP", "Other Modes"); 
        } else SC_REPORT_INFO("CAN_BSP", "Reset Mode");
        wait();
    }
}

void can_bsp::transmit_data() {
    vcml::can_frame tx_frame;
    tx_frame.dlc  = regs->tx_frame_info & 0xF;
    if (regs->frame_format)
        tx_frame.msgid  = static_cast<u32> (regs->frame_format, regs->tx_frame_info.range(6,5), regs->tx_id1, regs->tx_id2, regs->tx_id3, regs->tx_id4.range(7,3));
    else
        tx_frame.msgid  = static_cast<u32> ((regs->frame_format, regs->tx_frame_info.range(6,5) << 18), regs->tx_id1, regs->tx_id2.range(7,5));

    for (size_t i = 0; i < tx_frame.length(); i++)
        tx_frame.data[i] = regs->tx_data[i];

    SC_REPORT_INFO("CAN_BSP", "Transmitting data.");
    if (!(static_cast<bool> (regs->modes[1]))) {
        SC_REPORT_INFO("CAN_BSP", "Normal Mode");
        tx->put(&tx_frame);
    } else {
        SC_REPORT_INFO("CAN_BSP", "Self Test Mode");
        rx_fifo_p->put(&tx_frame);
    }
}