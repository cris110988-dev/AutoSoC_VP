// Copyright (c) 2025 Cadence Design Systems. All rights reserved, worldwide.
//         _
//       c a d e n c e
//
// Author: Cristopher Villegas // ernesto@cadence.com
//
#pragma once

#include <systemc>
#include <tlm>
#include "tlm_utils/simple_initiator_socket.h"
#include "tlm_utils/simple_target_socket.h"
#include "can_components.h"

using namespace vcml;

class can: public sc_core::sc_module {
public:
  // Input
  sc_in<bool> reset_n;

  // Outputs
  sc_out<bool> bus_off_on;
  sc_out<bool> irq_on;
  sc_out<bool> clk_out;
  sc_out<bool> self_test_ctrl;

  //--- Bus Port Target Socket Declaration ---
  tlm_utils::simple_target_socket<can, 32> bus_slave;

  //--- Tx Interface ---
  sc_port< tlm::tlm_blocking_put_if< vcml::can_frame* > > tx;
  
  //--- Rx Interface ---
  sc_export< tlm::tlm_blocking_put_if< vcml::can_frame* > > rx;

  // Constructor
  can(const sc_core::sc_module_name);

  // Destructor
  ~can();

  void b_transport(tlm::tlm_generic_payload&, sc_time&);

private:
  unsigned char* frame2ptr(can_frame&);

  // Register bank
  can_register_bank regs;

  // Interface Management Logic (IML)
  can_iml iml;

  // Receive FIFO (RX FIFO)
  can_circular_buffer rx_fifo;

  // Bit Stream Processor (BSP)
  can_bsp bsp;

  // Acceptance filter (ACF)
  can_acf acf;

  // Error Management Logic (EML)
  can_eml eml;

  // Signals
  //BSP
  sc_signal<bool> self_rx_request;
  sc_signal<bool> single_shot_tx;
  sc_signal<bool> tx_request;
  sc_signal<bool> tx_successful;

  // EML
  sc_signal<bool> tx_error;
  sc_signal<bool> rx_error;

  // Rx FIFO
  sc_signal<bool> release_buffer;

};
