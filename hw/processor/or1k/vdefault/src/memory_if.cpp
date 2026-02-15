// Copyright (c) 2025 Cadence Design Systems. All rights reserved, worldwide.
//         _
//       c a d e n c e
//
// Author: Cristopher Villegas // ernesto@cadence.com
//
#include "memory_if.h"

memory_if::memory_if(uint64_t size, bool silent):
    or1kiss::env(or1kiss::ENDIAN_BIG),
    m_size(size),
    mem_out("mem_out"),
    silent(silent)
    //m_memory(new unsigned char[size]())
{
    /*set_data_ptr(m_memory, 0, size - 1, 1);
    set_insn_ptr(m_memory, 0, size - 1, 0);*/
}

memory_if::~memory_if() {
    //delete[] m_memory;
}

bool memory_if::load(const char* filename) {
    std::ifstream file(filename, std::ios::binary | std::ios::ate);
    if (!file.is_open())
        return false;

    uint64_t fsize = file.tellg();
    fsize          = std::min(fsize, m_size);
    file.seekg(0, std::ios::beg);
    //file.read((char*)m_memory, fsize);
    // Add the out IF
    return true;
}

or1kiss::response memory_if::transact(const or1kiss::request& req, bool load) {
    if ((req.addr + req.size) > m_size) {
        if (!req.is_debug()) {
            fprintf(stderr, "(memory_if) bus error at address 0x%08" PRIx32 "\n",
                    req.addr);
            fflush(stderr);
            std::exit(-1);
        }

        return or1kiss::RESP_ERROR;
    }
    tlm::tlm_generic_payload mem_gp;
    sc_time offset = SC_ZERO_TIME;

    mem_gp.set_address  ( req.addr );
    mem_gp.set_data_ptr ( (unsigned char*) req.data );
    mem_gp.set_response_status ( tlm::TLM_INCOMPLETE_RESPONSE );
    unsigned int enable = 0xFFFFFFFF;
    mem_gp.set_byte_enable_ptr( (unsigned char*) &enable );
    mem_gp.set_byte_enable_length( 4 );
    switch (req.size) {
        case or1kiss::SIZE_BYTE:
            //*(uint8_t*)(m_memory + req.addr) = *(uint8_t*)req.data;
            mem_gp.set_data_length ( 1 );
            mem_gp.set_streaming_width ( 1 );
            break;

        case or1kiss::SIZE_HALFWORD:
            //*(uint16_t*)(m_memory + req.addr) = *(uint16_t*)req.data;
            mem_gp.set_data_length ( 2 );
            mem_gp.set_streaming_width ( 2 );
            break;

        case or1kiss::SIZE_WORD:
            //*(uint32_t*)(m_memory + req.addr) = *(uint32_t*)req.data;
            mem_gp.set_data_length ( 4 );
            mem_gp.set_streaming_width ( 4 );
            break;

        default:
            //std::memcpy(m_memory + req.addr, req.data, req.size);
            mem_gp.set_data_length ( req.size );
            mem_gp.set_streaming_width ( req.size );
            break;
    }
    if (req.is_write())
        mem_gp.set_command  ( tlm::TLM_WRITE_COMMAND );
    else
        mem_gp.set_command  ( tlm::TLM_READ_COMMAND );
    
    if (load) {
        if(!silent) SC_REPORT_INFO("or1k","Calling transport_dbg");
        mem_out->transport_dbg(mem_gp);
        if(!silent) SC_REPORT_INFO("or1k", mem_gp.get_response_string().c_str());
    } else {
        if(!silent) SC_REPORT_INFO("or1k","Calling b_transport");
        mem_out->b_transport(mem_gp, offset);
        wait(SC_ZERO_TIME);
        if(!silent) SC_REPORT_INFO("or1k", mem_gp.get_response_string().c_str());
    }
    
    if (!req.is_debug())
        req.cycles = 1;
    return or1kiss::RESP_SUCCESS;
}
