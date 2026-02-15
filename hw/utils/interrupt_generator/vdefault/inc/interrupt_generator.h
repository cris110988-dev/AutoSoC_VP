// Copyright (c) 2025 Cadence Design Systems. All rights reserved, worldwide.
//         _
//       c a d e n c e
//
// Author: Cristopher Villegas / ernesto@cadence.com
//

#pragma once

#include <systemc>
#include <tlm>
#include "tlm_utils/simple_initiator_socket.h"
#include "tlm_utils/simple_target_socket.h"

using namespace sc_core;

class interrupt_generator: public sc_core::sc_module {
public:
  // Bus Port Target Socket Declaration 
  tlm_utils::simple_target_socket<interrupt_generator, 32> bus_slave;

  // Interruption output
  sc_out<bool> irq_o;

  // Constructor
  interrupt_generator(const sc_core::sc_module_name);

  // Destructor
  ~interrupt_generator();

private:
  void b_transport(tlm::tlm_generic_payload&, sc_time&);
  void count_thread();

  uint32_t counter;
  bool irq;
};