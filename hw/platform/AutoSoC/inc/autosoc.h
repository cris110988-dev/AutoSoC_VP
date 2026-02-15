// Copyright (c) 2025 Cadence Design Systems. All rights reserved, worldwide.
//         _
//       c a d e n c e
//
// Author: Cristopher Villegas / ernesto@cadence.com
//
#include <catalog.h>

SC_MODULE(AutoSoC) {
  or1k_wrapper or1k;
  memory<0x20000000> rom;
  memory<0x20000000> ram;
  UartSC uart;
  TermSC terminal;
  can can_m;
  interrupt_generator intgen;
  crouter<1,5> wb_bus;
  /* Signals */
  sc_signal<bool> zero_b;
  sc_signal<bool> reset_n;
  sc_signal<bool> bus_off_on;
  sc_signal<bool> can_irq;
  sc_signal<bool> can_irq_n;
  sc_signal<bool> clk_out;
  sc_signal<bool> self_test_ctrl;
  sc_signal<bool> uart_irq;
  sc_signal<bool> intgen_irq;

  SC_CTOR(AutoSoC):
  or1k("or1k"),
  rom("rom"),
  ram("ram"),
  uart("uart"),
  terminal("term"),
  can_m("can"),
  intgen("intgen"),
  wb_bus("wb_bus")
  {
    // bind calls
    for (unsigned i=0; i<32; i++) {
     switch (i) {
      case 2 : or1k.irq[2]->bind(uart_irq); break;
      case 19: or1k.irq[19]->bind(intgen_irq); break;
      case 20: or1k.irq[20]->bind(can_irq_n); break;
      default: or1k.irq[i]->bind(zero_b);
    } }

    or1k.cpu_out.bind(*(wb_bus.inputs[0]));
    (*(wb_bus.outputs[0])).bind(rom.mem_in);
    (*(wb_bus.outputs[1])).bind(ram.mem_in);
    (*(wb_bus.outputs[2])).bind(uart.bus);
    (*(wb_bus.outputs[3])).bind(can_m.bus_slave);
    (*(wb_bus.outputs[4])).bind(intgen.bus_slave);
    intgen.irq_o(intgen_irq);
    uart.tx(terminal.rx);
    terminal.tx(uart.rx);
    can_m.tx(can_m.rx);
    can_m.reset_n(reset_n);
    can_m.bus_off_on(bus_off_on);
    can_m.irq_on(can_irq);
    can_m.clk_out(clk_out);
    can_m.self_test_ctrl(self_test_ctrl);

    SC_METHOD(invert_signal);
    sensitive << can_irq;
  }

  void invert_signal() {
    can_irq_n.write(~can_irq.read());
  }
};