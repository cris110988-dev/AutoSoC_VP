// Copyright (c) 2025 Cadence Design Systems. All rights reserved, worldwide.
//         _
//       c a d e n c e
//
// Author: Cristopher Villegas / ernesto@cadence.com
//
#include "can_circular_buffer.h"

using namespace sc_core;

can_circular_buffer::can_circular_buffer(const sc_core::sc_module_name nm, const unsigned int & N, can_register_bank* reg_bank): sc_module(nm)
    ,in("in")
    ,release_buffer("release_buffer")
    ,N_size(N)
    ,wr_ptr(0)
    ,rd_ptr(0)
    ,full(false)
{
    regs = new can_register_bank("rx_fifo_regs");
    regs = reg_bank;
    
    buffer = new sc_uint<8> [N_size];

    in(*this);

    regs->rx_frame_info = buffer;
    regs->rx_id1        = buffer+1;
    regs->rx_id2        = buffer+2;
    regs->rx_id3        = buffer+3;
    regs->rx_id4        = buffer+4;
    regs->rx_data       = buffer+5;

    SC_THREAD(release_thread);
    sensitive << release_buffer.pos();
}

can_circular_buffer::~can_circular_buffer(){
    delete [] buffer;
}

void can_circular_buffer::release_thread() {
    while(true) {
        if (!empty()) {
            free_data();
            sc_uint<8> dlc = *regs->rx_frame_info & 0xF;
            bool ff = (*regs->rx_frame_info & 0x80) >> 7;
            free_data();
            free_data();
            if (ff) {
                free_data();
                free_data();
            }

            for (size_t i = 0; i < dlc; i++)
                free_data();

            cout << "Read pointer: " << (unsigned int) rd_ptr << endl;
            cout << "Write pointer: " << (unsigned int) wr_ptr << endl;

            regs->rx_frame_info = buffer+rd_ptr;
            regs->rx_id1        = buffer+rd_ptr+1;
            regs->rx_id2        = buffer+rd_ptr+2;
            regs->rx_id3        = buffer+rd_ptr+3;
            regs->rx_id4        = buffer+rd_ptr+4;
            regs->rx_data       = buffer+rd_ptr+5;

            regs->status[1] = 0;
            regs->receive_int = ~empty();
        } else {
            regs->status[0] = 0;
            regs->receive_int = 0b1;
        }
        wait();
    }
}

bool can_circular_buffer::put_data(const sc_uint<8>& data) {
    if (!full) {
        buffer[wr_ptr] = data;
        wr_ptr = (wr_ptr + 1) % N_size;
        if (wr_ptr == rd_ptr) {
            full = true;
            regs->status[1] = full;
        }
        return true;
    } else return false;
}

bool can_circular_buffer::free_data() {
    if(!empty()) {
        rd_ptr = (rd_ptr + 1) % N_size;
        full = false;
        return true;
    } else return false;
}

bool can_circular_buffer::empty() {
    return (!full && (rd_ptr == wr_ptr));
}

void can_circular_buffer::put(vcml::can_frame* const & data) {
    if (!full) {
        uint8_t dlc = (uint8_t) data->dlc;
        uint8_t rtr = ((uint8_t) data->is_rtr()) << 6;
        uint8_t eff = ((uint8_t) data->is_eff()) << 7;
    
        sc_uint<8> frame_info = eff | rtr | dlc;

        put_data(eff | rtr | dlc);                                        // rx_frame_info
        if (data->is_eff()) {
            put_data((data->msgid & 0x1FE00000) >> 21);                   // rx_id1
            put_data((data->msgid & 0x1FE000) >> 13);                     // rx_id2
            put_data((data->msgid & 0x1FE0) >> 5);                        // rx_id3
            put_data(((data->msgid & 0x1F) << 3) | (data->is_rtr() << 2));// rx_id4
        } else {
            put_data((data->msgid & 0x7F8) >> 3);  // rx_id1
            put_data(((data->msgid & 0x7) << 5) | (data->is_rtr() << 4)); // rx_id2
        }
    
        for (size_t i = 0; i < data->length(); i++)
            put_data(data->data[i]);                    // rx_data[i]

        regs->status[0] = 1;
    }
}