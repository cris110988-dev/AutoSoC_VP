// Copyright (c) 2025 Cadence Design Systems. All rights reserved, worldwide.
//         _
//       c a d e n c e
//
// Author: Cristopher Villegas // ernesto@cadence.com
//
#ifndef MEMORY_IF_H
#define MEMORY_IF_H


#include <systemc.h>
#include <tlm_utils/simple_initiator_socket.h>
#include <or1kiss.h>

class memory_if: public or1kiss::env {
private:
    uint64_t m_size;
    // Disabled
    memory_if();
    memory_if(const memory_if&);

public:
    memory_if(uint64_t size, bool silent);
    virtual ~memory_if();

    tlm_utils::simple_initiator_socket<memory_if, 32> mem_out;
    bool silent;
    
    //inline unsigned char* get_ptr() const { return m_memory; }
    inline uint64_t get_size() const { return m_size; }
    bool load(const char*);
    virtual or1kiss::response transact(const or1kiss::request& reg, bool load = false);
};

#endif
