// Copyright (c) 2025 Cadence Design Systems. All rights reserved, worldwide.
//         _
//       c a d e n c e
//
// Author: Cristopher Villegas // ernesto@cadence.com
//
#include "can.h"

using namespace sc_core;

can::can(const sc_module_name nm): sc_module(nm)
    ,reset_n("reset_n")
    ,bus_off_on("bus_off_on")
    ,irq_on("irq_on")
    ,clk_out("clk_out")
    ,self_test_ctrl("self_test_ctrl")
    ,bus_slave("bus_slave")
    ,tx("tx")
    ,rx("rx")
    ,regs("register_bank")
    ,iml("iml",&regs)
    ,rx_fifo("rx_fifo",64, &regs)
    ,bsp("bsp",&regs)
    ,acf("acf",&regs)
    ,eml("eml",&regs)
    ,self_rx_request("self_rx_request")
    ,single_shot_tx("single_shot_tx")
    ,tx_request("tx_request")
    ,tx_error("tx_error")
    ,rx_error("rx_error")
    ,release_buffer("release_buffer")
{
    this->bus_slave.register_b_transport(this, &can::b_transport);

    // INTERFACE MANAGEMENT LOGIC (IML)
    iml.reset_n(reset_n);
    iml.self_rx_request.bind(self_rx_request);
    iml.release_buffer.bind(release_buffer);
    iml.single_shot_tx.bind(single_shot_tx);
    iml.tx_request(tx_request);
    iml.irq(irq_on);

    // BIT STREAM PROCESSOR (BSP)
    bsp.self_rx_request.bind(self_rx_request);
    bsp.single_shot_tx.bind(single_shot_tx);
    bsp.tx_request(tx_request);
    bsp.bus_off_on.bind(bus_off_on);
    bsp.tx_successful(tx_successful);
    bsp.tx.bind(tx);
    bsp.rx_fifo_p(rx_fifo.in);

    // Tx FIFO
    rx_fifo.release_buffer(release_buffer);
    /*rx_fifo.overrun(overrun);
    rx_fifo.info_empty(info_empty);
    rx_fifo.info_cnt(info_cnt);*/

    // Rx FIFO
    // Receive Buffer
    
    // ACCEPTANCE FILTER (ACF)
    acf.rx_fifo_p(rx_fifo.in);
    rx(acf.rx);

    // ERROR MANAGEMENT LOGIC (EML)
    eml.tx_error(tx_error);
    eml.rx_error(rx_error);
}

can::~can() {
}

void can::b_transport(tlm::tlm_generic_payload& gp, sc_time& delay) {
    unsigned int addr = gp.get_address();
    unsigned char* data_ptr = gp.get_data_ptr();
    uint32_t data;
    unsigned int dlen = 4;
    delay += sc_time(10,SC_NS);
    switch (gp.get_command()){
      case tlm::TLM_READ_COMMAND:
           data = ((uint8_t) iml.read(addr)) << 24;
           memcpy(data_ptr,&data,dlen);
           gp.set_dmi_allowed(false);
           gp.set_response_status(tlm::TLM_OK_RESPONSE);
           break;
      case tlm::TLM_WRITE_COMMAND:
           iml.write(addr,*reinterpret_cast<uint32_t*>(data_ptr));
           gp.set_response_status(tlm::TLM_OK_RESPONSE);
           break;
      default:
           gp.set_response_status(tlm::TLM_GENERIC_ERROR_RESPONSE);
           break;
    } // end switch 
}

/*void can::put(vcml::can_frame* const & data) {
    vcml::can_frame frame;
    u8* frame_data = reinterpret_cast<u8*> (data);
    frame.msgid = static_cast<u32> ((frame_data[3]<<24) + (frame_data[2]<<16) + (frame_data[1]<<8) + frame_data[0]);
    u8 len = static_cast<u8> (frame_data[4]);
    frame.dlc = len2dlc(len);
    frame.flags = static_cast<u8> (frame_data[5]);
    for(unsigned int i=0; i<len ; i++) {
        frame.data[i] = static_cast<u8> (frame_data[i+6]);
    }
    //tx.put(frame);
}*/

unsigned char* can::frame2ptr(can_frame& frame) {
    return reinterpret_cast<unsigned char*> (&frame);
    //for(unsigned int i=0; i<4; i++) {
    //    *data_ptr = static_cast<unsigned char> ((frame.msgid >> 8*i) && 0xFF);
    //    data_ptr++;
    //}
    //data_ptr = static_cast<unsigned char> (frame.dlc);
    //data_ptr++;
    //data_ptr = static_cast<unsigned char> (frame.flags);
    //data_ptr++;
    //unsigned int n_data = dlc2len(frame.dlc);
    //for(unsigned int i=0; i<n_data; i++) {
    //    *data_ptr = static_cast<unsigned char> (frame.data[i]);
    //    data_ptr++;
    //}
    //data_ptr-=(n_data+6);
    //return data_ptr;
}