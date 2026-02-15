// Copyright (c) 2025 Cadence Design Systems. All rights reserved, worldwide.
//         _
//       c a d e n c e
//
// Author: Cristopher Villegas / ernesto@cadence.com
//
#pragma once
#include <systemc.h>
#include <sstream>
#include "can_register_bank.h"

class can_iml: public sc_core::sc_module {
public:
  SC_HAS_PROCESS(can_iml);
  // Inputs
  // Reset input
  sc_in<bool> reset_n;

  // Outputs
  sc_out<bool> self_rx_request;
  sc_out<bool> release_buffer;
  sc_out<bool> single_shot_tx;
  sc_out<bool> tx_request;

  // Interrupt
  sc_out<bool> irq;

  can_iml(const sc_core::sc_module_name, can_register_bank*);
  ~can_iml();

  // Register access methods
  void write(uint32_t&, uint32_t&);
  sc_uint<8> read(uint32_t&);

private:
  can_register_bank* regs;
  sc_uint<8>* ram;
  sc_uint<8> irq_reg;
  uint8_t dlc = 0;
  uint8_t data_cnt = 0;
  bool tx_buf_full = false;

  void reset_thread();
  void tx_data_full();
  void reset_all();
  void update_cmr_signals();
  //void update_status_reg();
  void update_tx_cmds();
  //void update_modes_signals();]
  void clear_irq_reg();
  void update_intr_reg();
  void update_irq();
};