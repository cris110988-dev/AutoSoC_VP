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
#include "can_vcml.h"

class can_acf: public sc_core::sc_module,
               public virtual tlm::tlm_blocking_put_if<vcml::can_frame*> {
public:
    can_acf(const sc_core::sc_module_name, can_register_bank*);
    ~can_acf();

    // Rx Interface
    sc_export<tlm::tlm_blocking_put_if< vcml::can_frame* > > rx;

    // Rx FIFO Write Interface
    sc_port<tlm::tlm_blocking_put_if< vcml::can_frame* > > rx_fifo_p;
    
private:
    void put(vcml::can_frame* const &);
    bool acceptance_filter(vcml::can_frame* const &);
    can_register_bank* regs;
};
