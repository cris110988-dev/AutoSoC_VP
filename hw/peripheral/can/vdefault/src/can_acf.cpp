// Copyright (c) 2025 Cadence Design Systems. All rights reserved, worldwide.
//         _
//       c a d e n c e
//
// Author: Cristopher Villegas / ernesto@cadence.com
//

#include "can_acf.h"

using namespace sc_core;

can_acf::can_acf(const sc_module_name nm, can_register_bank* reg_bank): sc_module(nm)
    ,rx("rx")
    ,rx_fifo_p("rx_fifo_p") {
    regs = new can_register_bank("acf_regs");
    regs = reg_bank;
    rx(*this);
}

can_acf::~can_acf() {
}

void can_acf::put(vcml::can_frame* const & data) {
    SC_REPORT_INFO("CAN", "Rx port: Data received");
    if (regs->status[1]) {
        SC_REPORT_INFO("CAN", "Frame received");
        if (acceptance_filter(data)) {
            SC_REPORT_INFO("CAN", "Data accepted");
            rx_fifo_p->put(data);
            regs->receive_int = 0b1;
        } else
            SC_REPORT_INFO("CAN", "Data ignored");
    } else SC_REPORT_INFO("CAN", "Data overrun: Frame deleted");
}

bool can_acf::acceptance_filter(vcml::can_frame* const & data) {
    if (regs->modes[3]) {      // Single ACF
        uint32_t msg;
        uint32_t msg_f;
        uint32_t acr = (regs->acceptance_code_0 << 24) | (regs->acceptance_code_1 << 16) | (regs->acceptance_code_2 << 8) | regs->acceptance_code_3;
        uint32_t amr = (regs->acceptance_mask_0 << 24) | (regs->acceptance_mask_1 << 16) | (regs->acceptance_mask_2 << 8) | regs->acceptance_mask_3;
        if (data->is_eff()) {   // Extended frame
            msg = (data->id() << 3) | (data->is_rtr() << 2);
            msg_f = ~(msg ^ acr) | amr | 0x3;
            return (msg_f == 0xFFFFFFFF);
        } else {                // Standard frame
            msg = ((data->id() << 3) & 0xFFE00000) | (data->is_rtr() << 20) | (data->data[0] << 8) | data->data[1];
            msg_f = ~(msg ^ acr) | amr | 0x000F0000;
            return (msg_f == 0xFFFFFFFF);
        }
    } else {                    // Dual ACF
        if (data->is_eff()) {   // Extended frame
            uint16_t msg;
            uint16_t msg_f1;
            uint16_t msg_f2;
            uint16_t acr_f1 = (regs->acceptance_code_0 << 8) | regs->acceptance_code_1;
            uint16_t amr_f1 = (regs->acceptance_mask_0 << 8) | regs->acceptance_mask_1;
            uint16_t acr_f2 = (regs->acceptance_code_2 << 8) | regs->acceptance_code_3;
            uint16_t amr_f2 = (regs->acceptance_mask_2 << 8) | regs->acceptance_mask_3;
            msg = data->id() >> 13;
            msg_f1 = ~(msg ^ acr_f1) | amr_f1;
            msg_f2 = ~(msg ^ acr_f2) | amr_f2;
            return (msg_f1 == 0xFF) | (msg_f2 == 0xFF);
        } else {                 // Standard frame
            uint32_t msg_f1;
            uint16_t msg_f2;
            uint32_t acr_f1 = (regs->acceptance_code_0 << 12) | (regs->acceptance_code_1 << 4) | regs->acceptance_code_3.range(3,0);
            uint32_t amr_f1 = (regs->acceptance_mask_0 << 12) | (regs->acceptance_mask_1 << 4) | regs->acceptance_mask_3.range(3,0);
            uint16_t acr_f2 = (regs->acceptance_code_2 << 4) | regs->acceptance_code_3.range(7,4);
            uint16_t amr_f2 = (regs->acceptance_mask_2 << 4) | regs->acceptance_mask_3.range(7,4);
            msg_f1 = ~((((data->id() & 0xFFF40000) >> 9) | (data->is_rtr() << 8) | data->data[0]) ^ acr_f1) | amr_f1;
            msg_f2 = ~((((data->id() & 0xFFF40000) >> 17) | data->is_rtr()) ^ acr_f2) | amr_f2;
            return (msg_f1 == 0xFFFFF) | (msg_f2 == 0xFFF);
        }
    }
}