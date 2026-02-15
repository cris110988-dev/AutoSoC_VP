#include <crouter.h>

template<int NUM_TARGETS, int NUM_INITIATORS>
crouter<NUM_TARGETS, NUM_INITIATORS>::crouter(const sc_core::sc_module_name nm): sc_module(nm),
	silent("silent", false) {
	for (unsigned int i = 0; i < NUM_TARGETS; i++) {
		char txt[20];
		sprintf(txt, "input_%d", i);
		inputs[i] = new tlm_utils::simple_target_socket_tagged<crouter>(txt);
		inputs[i]->register_b_transport(this, &crouter::b_transport, i);
		inputs[i]->register_transport_dbg(this, &crouter::transport_dbg, i);
	}

	for (int i = 0; i < NUM_INITIATORS; i++) {
		char txt[20];
		sprintf(txt, "output_%d", i);
		outputs[i] = new tlm_utils::simple_initiator_socket_tagged<crouter>(txt);
	}
}

template<int NUM_TARGETS, int NUM_INITIATORS>
crouter<NUM_TARGETS, NUM_INITIATORS>::~crouter() {
	for (unsigned int i = 0; i < NUM_INITIATORS; i++)
		delete outputs[i];
	for (unsigned int i = 0; i < NUM_TARGETS; i++)
		delete inputs[i];
}

template<int NUM_TARGETS, int NUM_INITIATORS>
unsigned int crouter<NUM_TARGETS, NUM_INITIATORS>::decode_address(unsigned int addr) {
	unsigned index;
	if(addr >= EXT_ROM_BASE_ADDR && addr < (EXT_ROM_BASE_ADDR+(EXT_ROM_SIZE))) {
        index = EXT_ROM_INDEX;
	} else if(addr >= EXT_RAM_BASE_ADDR && addr < (EXT_RAM_BASE_ADDR+(EXT_RAM_SIZE))) {
		index = EXT_RAM_INDEX;
	} else if(addr >= UART_BASE_ADDR && addr < (UART_BASE_ADDR+(UART_SIZE))) {
		index = UART_INDEX;
	} else if(addr >= CAN_BASE_ADDR && addr < (CAN_BASE_ADDR+(CAN_SIZE))) {
		index = CAN_INDEX;
	} else if(addr >= INTGEN_BASE_ADDR && addr < (INTGEN_BASE_ADDR+(INTGEN_SIZE))) {
		index = INTGEN_INDEX;
	} else {
	    index=1000;
	}
    return index;
}

template<int NUM_TARGETS, int NUM_INITIATORS>
unsigned int crouter<NUM_TARGETS, NUM_INITIATORS>::remove_offset_from(unsigned int addr) {
	unsigned int address;
	if(addr >= EXT_ROM_BASE_ADDR && addr < (EXT_ROM_BASE_ADDR+(EXT_ROM_SIZE))) {
        address = addr - EXT_ROM_BASE_ADDR;
	} else if(addr >= EXT_RAM_BASE_ADDR && addr < (EXT_RAM_BASE_ADDR+(EXT_RAM_SIZE))) {
        address = addr - EXT_RAM_BASE_ADDR;
	} else if(addr >= UART_BASE_ADDR && addr < (UART_BASE_ADDR+(UART_SIZE))) {
		address = addr - UART_BASE_ADDR;
	} else if(addr >= CAN_BASE_ADDR && addr < (CAN_BASE_ADDR+(CAN_SIZE))) {
		address = addr - CAN_BASE_ADDR;
	} else if(addr >= INTGEN_BASE_ADDR && addr < (INTGEN_BASE_ADDR+(INTGEN_SIZE))) {
		address = addr - INTGEN_BASE_ADDR;
	} else {
	    address=addr;
	}
	
	return address;
}

template<int NUM_TARGETS, int NUM_INITIATORS>
void crouter<NUM_TARGETS, NUM_INITIATORS>::b_transport(int id, tlm::tlm_generic_payload& tr, sc_core::sc_time& delay) {
	unsigned int address = tr.get_address();
	unsigned int target_nr = decode_address( address );

	if(!silent.get_value())
		cout << name() << ".b_transport: New access: address=0x" << hex << address << ", target_nr=0x" << target_nr << endl;
	if(target_nr < NUM_INITIATORS) {
		tr.set_address(remove_offset_from(address));
		( *outputs[target_nr] )->b_transport( tr, delay );
	} else {   //handle unmapped slaves, default slave functionality!
		if(tr.is_read()) {
			int temp = 0xDEADDEAD;
			memcpy(tr.get_data_ptr(), &temp, 4);
		}
		SC_REPORT_INFO("Router","Attempted access to unmapped peripheral!");
		tr.set_response_status( tlm::TLM_ADDRESS_ERROR_RESPONSE );
	}
}

template<int NUM_TARGETS, int NUM_INITIATORS>
unsigned int crouter<NUM_TARGETS, NUM_INITIATORS>::transport_dbg(int id, tlm::tlm_generic_payload& tr) {
	unsigned int address = tr.get_address();
	unsigned int target_nr = decode_address( address );
    unsigned int len = tr.get_data_length();

	if(!silent.get_value())
        cout << name() << "transport_dbg: New access: address=0x" << hex << address << ", target_nr=0x" << target_nr << endl;
	if(target_nr == 0) {
		tr.set_address(remove_offset_from(address));
	    ( *outputs[target_nr] )->transport_dbg(tr);
	} else {   //handle unmapped slaves, default slave functionality!
		if(tr.is_read()) {
		    int temp = 0xDEADDEAD;
			memcpy(tr.get_data_ptr(), &temp, 4);
		}
		SC_REPORT_INFO("Router","Attempted access to unmapped peripheral!");
		tr.set_response_status( tlm::TLM_ADDRESS_ERROR_RESPONSE );
	}
    return len;
}

#include <crouter_reg_types.h>
