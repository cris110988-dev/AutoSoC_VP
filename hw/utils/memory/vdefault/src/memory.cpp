#include "memory.h"

using namespace sc_core;

template<unsigned int SIZE>
memory<SIZE>::memory(const sc_module_name nm): sc_module(nm),
    mem_in("mem_in"),
	silent("silent",false),
    MEM_SIZE(SIZE) {
		mem_in.register_b_transport(this, &memory::b_transport);
        mem_in.register_transport_dbg(this, &memory::transport_dbg);
		mem = new unsigned char[MEM_SIZE];
}

template<unsigned int SIZE>
void memory<SIZE>::access_mem(unsigned int addr, unsigned int length, unsigned char * data_ptr, command dir) {
    if(dir==READ_TLM) {
        memcpy(data_ptr, &mem[addr], length);
	} else {
        memcpy(&mem[addr], data_ptr, length);
	}
}

template<unsigned int SIZE>
void memory<SIZE>::b_transport(tlm::tlm_generic_payload& mem_tr, sc_core::sc_time& delay) {
	tlm::tlm_command cmd 	= mem_tr.get_command();
	unsigned int adr 	= mem_tr.get_address(); //tr addr is byte address.
	unsigned char* ptr 	= mem_tr.get_data_ptr();
	unsigned int len 	= mem_tr.get_data_length();

	if(!silent.get_value())
        cout << name() << ": Got new memory access: addr=0x" << hex << adr << ", size=0x" << len << ", direction=" << (cmd==tlm::TLM_READ_COMMAND ? "READ_TLM":"WRITE_TLM") << endl;
		adr = adr & 0xFFFFFFF; //Max 1MB offset/size
		
		if ((adr+len) > MEM_SIZE ) { //if outside memory boundary
			SC_REPORT_ERROR("Memory","Target does not support given generic payload transaction");
		} else if ( cmd == tlm::TLM_READ_COMMAND ) {
			access_mem(adr, len, ptr, READ_TLM);
		} else if ( cmd == tlm::TLM_WRITE_COMMAND ) {
			access_mem(adr, len, ptr, WRITE_TLM);
		}

		mem_tr.set_response_status( tlm::TLM_OK_RESPONSE );
}

template<unsigned int SIZE>
unsigned int memory<SIZE>::transport_dbg(tlm::tlm_generic_payload& mem_tr) {
	tlm::tlm_command cmd 	= mem_tr.get_command();
	unsigned int adr 	= mem_tr.get_address(); //tr addr is byte address.
	unsigned char* ptr 	= mem_tr.get_data_ptr();
	unsigned int len 	= mem_tr.get_data_length();
    
    if(!silent.get_value())
		cout << name() << ": Got new memory access: addr=0x" << hex << adr << ", size=0x" << len << ", direction=" << (cmd==tlm::TLM_READ_COMMAND ? "READ_TLM":"WRITE_TLM") << endl;
	adr = adr & 0xFFFFFFF; //Max 10MB offset/size
	       
	if ((adr+len) > MEM_SIZE ) { //if outside memory boundary
		SC_REPORT_ERROR("Memory","Target does not support given generic payload transaction");
	} else if ( cmd == tlm::TLM_READ_COMMAND ) {
		access_mem(adr, len, ptr, READ_TLM);
	} else if ( cmd == tlm::TLM_WRITE_COMMAND ) {
		access_mem(adr, len, ptr, WRITE_TLM);
	}

	mem_tr.set_response_status( tlm::TLM_OK_RESPONSE );
    return len;
}

template<unsigned int SIZE>
memory<SIZE>::~memory() {
    delete[] mem;
}

#include <mem_reg_types.h>