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

class can_circular_buffer: public sc_core::sc_module, 
                           public virtual tlm::tlm_blocking_put_if<vcml::can_frame*> 
{
public:
    SC_HAS_PROCESS(can_circular_buffer);
    sc_export<tlm::tlm_blocking_put_if< vcml::can_frame* > > in;
    sc_in<bool> release_buffer;

    can_circular_buffer(const sc_core::sc_module_name, const unsigned int&, can_register_bank*);
    ~can_circular_buffer();

    void release_thread();
    bool put_data(const sc_uint<8>&);
    bool free_data();
    void put(vcml::can_frame* const &);
    bool empty();
    
private:
    unsigned int N_size;
    sc_uint<8>* buffer;
    unsigned int wr_ptr;
    unsigned int rd_ptr;
    bool full;
    can_register_bank* regs;
};