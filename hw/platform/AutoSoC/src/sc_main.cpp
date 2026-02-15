// Copyright (c) 2025 Cadence Design Systems. All rights reserved, worldwide.
//         _
//       c a d e n c e
//
// Author: Cristopher Villegas // ernesto@cadence.com
//

#ifndef SC_INCLUDE_DYNAMIC_PROCESSES
#define SC_INCLUDE_DYNAMIC_PROCESSES
#endif


#include <autosoc.h>

int sc_main(int argc, char** argv) {
  //sc_report_handler::set_verbosity_level(SC_LOW);
  
  cci::cci_register_broker(new cci_utils::consuming_broker("Broker"));
  cci::cci_broker_handle broker(cci::cci_get_global_broker(cci::cci_originator("Broker")));

  broker.set_preset_cci_value("autosoc.or1k.elffile", cci::cci_value(ELF_FILE_OR1K));
  broker.set_preset_cci_value("autosoc.or1k.memsize", cci::cci_value(0xE1000008));
  broker.set_preset_cci_value("autosoc.or1k.silent", cci::cci_value(true));
  broker.set_preset_cci_value("autosoc.rom.silent", cci::cci_value(true));
  broker.set_preset_cci_value("autosoc.ram.silent", cci::cci_value(true));
  broker.set_preset_cci_value("autosoc.wb_bus.silent", cci::cci_value(true));
  //broker.set_preset_cci_value("autosoc.or1k.tracelife", cci::cci_value("run/trace_can.log"));
  //broker.set_preset_cci_value("autosoc.or1k.debugport", cci::cci_value(44044));
  //broker.set_preset_cci_value("autosoc.term.wait_exit", cci::cci_value(false));

  AutoSoC autosoc("autosoc");

  // Signal tracing
  sc_trace_file *tf = sc_create_vcd_trace_file("run/AutoSoC_waves");
  sc_trace ( tf, autosoc.can_m.irq_on , autosoc.can_m.irq_on.name() ) ;

  sc_core::sc_start();
  sc_close_vcd_trace_file( tf ) ;

  return 0;
}