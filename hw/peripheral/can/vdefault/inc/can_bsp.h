// Copyright (c) 2025 Cadence Design Systems. All rights reserved, worldwide.
//         _
//       c a d e n c e
//
// Author: Cristopher Villegas / ernesto@cadence.com
//
#pragma once
#include <systemc.h>
#include <tlm.h>
#include "can_register_bank.h"
#include "can_circular_buffer.h"
#include "can_vcml.h"

class can_bsp: public sc_core::sc_module {
public:
    SC_HAS_PROCESS(can_bsp);
    // Inputs
    sc_in<bool> self_rx_request;
    sc_in<bool> single_shot_tx;
    sc_in<bool> tx_request;
    sc_in<bool> tx_successful;

    // Outputs
    sc_out<bool> bus_off_on;

    sc_port<tlm::tlm_blocking_put_if< vcml::can_frame* > > tx;

    // Rx FIFO Write Interface
    sc_port<tlm::tlm_blocking_put_if< vcml::can_frame* > > rx_fifo_p;

    can_bsp(const sc_module_name, can_register_bank*);
    ~can_bsp();
    
private:
    void tx_process();
    void transmit_data();

    can_register_bank* regs;
};