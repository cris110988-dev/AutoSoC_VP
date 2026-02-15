// Copyright (c) 2025 Cadence Design Systems. All rights reserved, worldwide.
//         _
//       c a d e n c e
//
// Author: Cristopher Villegas / ernesto@cadence.com
//

#include <interrupt_generator.h>

interrupt_generator::interrupt_generator(const sc_module_name nm): sc_module(nm)
    ,counter(0)
    ,irq(false)
{
    SC_HAS_PROCESS(interrupt_generator);
    this->bus_slave.register_b_transport(this, &interrupt_generator::b_transport);

    SC_THREAD(count_thread);
}

interrupt_generator::~interrupt_generator(){}

void interrupt_generator::b_transport(tlm::tlm_generic_payload& gp, sc_time& delay) {
    unsigned int addr = gp.get_address();
    unsigned char* data_ptr = gp.get_data_ptr();
    uint32_t data;
    unsigned int dlen = 4;
    delay += sc_time(2,SC_NS);
    switch (gp.get_command()){
      case tlm::TLM_READ_COMMAND:
        if (addr & 0x1)
            data = 0x0;
        else data = (uint32_t) irq;
        memcpy(data_ptr,&data,dlen);
        gp.set_dmi_allowed(false);
        gp.set_response_status(tlm::TLM_OK_RESPONSE);
        break;
      case tlm::TLM_WRITE_COMMAND:
        if (addr & 0x1)
            counter = *reinterpret_cast<uint32_t*>(data_ptr);
        else {
            irq = false;
            irq_o.write(false);
        }
        gp.set_response_status(tlm::TLM_OK_RESPONSE);
        break;
      default:
        gp.set_response_status(tlm::TLM_GENERIC_ERROR_RESPONSE);
        break;
    } // end switch 
}

void interrupt_generator::count_thread() {
    for(;;) {
        if(!irq) {
            if(counter == 1) {
                irq = true;
            }
            counter = counter - 1;
        } else irq_o.write(true);
        wait(20, SC_NS);
    }
}