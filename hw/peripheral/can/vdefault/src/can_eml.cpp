// Copyright (c) 2025 Cadence Design Systems. All rights reserved, worldwide.
//         _
//       c a d e n c e
//
// Author: Cristopher Villegas / ernesto@cadence.com
//

#include "can_eml.h"

using namespace sc_core;

can_eml::can_eml(const sc_module_name nm, can_register_bank* reg_bank): sc_module(nm)
    ,rx_error("rx_error")
    ,tx_error("tx_error")
{
    regs = new can_register_bank("eml_regs");
    regs = reg_bank;

    SC_THREAD(incr_rx_err_cnt);
    sensitive << rx_error;

    SC_THREAD(incr_tx_err_cnt);
    sensitive << tx_error;
}

can_eml::~can_eml() {
}

void can_eml::incr_rx_err_cnt() {
    for(;;) {
        if((!regs->reset_mode) & (regs->rx_err_cnt < regs->error_warning_limit)) {
            regs->rx_err_cnt++;
            update_status_reg();
        } else if ((!regs->reset_mode) & (regs->rx_err_cnt == regs->error_warning_limit))
            regs->rx_err_cnt = 0;
        wait();
    }
}

void can_eml::incr_tx_err_cnt() {
    for(;;) {
        if((!regs->reset_mode) & (regs->tx_err_cnt < regs->error_warning_limit)) {
            regs->tx_err_cnt++;
            update_status_reg();
        } else if ((!regs->reset_mode) & (regs->tx_err_cnt == regs->error_warning_limit))
            regs->tx_err_cnt = 127;
        wait();
    }
}

void can_eml::update_status_reg() {
    regs->status[7] = (regs->rx_err_cnt == regs->error_warning_limit) | (regs->tx_err_cnt == regs->error_warning_limit);
}