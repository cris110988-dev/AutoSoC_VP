// Copyright (c) 2025 Cadence Design Systems. All rights reserved, worldwide.
//         _
//       c a d e n c e
//
// Author: Cristopher Villegas / ernesto@cadence.com
//

#pragma once
#include <systemc.h>
#include "can_register_bank.h"

class can_eml: public sc_core::sc_module {
public:
    SC_HAS_PROCESS(can_eml);
    
    can_eml(const sc_core::sc_module_name, can_register_bank*);
    ~can_eml();

    sc_in<bool> rx_error;
    sc_in<bool> tx_error;

    // Point to register bank
    void set_register_bank(can_register_bank&);

private:
    void incr_rx_err_cnt();
    void incr_tx_err_cnt();
    void update_status_reg();
    can_register_bank* regs;
};