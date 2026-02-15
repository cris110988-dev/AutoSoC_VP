#pragma once

#include <systemc>
#include <tlm>
#include "tlm_utils/simple_target_socket.h"
#include "memory_types.h"
#include <cci_configuration>

using namespace cci;

template<unsigned int SIZE>
class memory: public sc_core::sc_module {
public:
	tlm_utils::simple_target_socket<memory> mem_in;

	memory(const sc_core::sc_module_name);
    ~memory();

	void b_transport(tlm::tlm_generic_payload&, sc_core::sc_time&);
	unsigned int transport_dbg(tlm::tlm_generic_payload&);

private:
	cci_param<bool, CCI_IMMUTABLE_PARAM> silent;
	unsigned char * mem;
	unsigned int MEM_SIZE;
	void access_mem(unsigned int, unsigned int, unsigned char*, command);
};