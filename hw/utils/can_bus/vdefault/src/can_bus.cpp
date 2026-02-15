// Copyright (c) 2021 Cadence Design Systems. All rights reserved, worldwide.
// Author: Cristopher Villegas / ernesto@cadence.com
//
#include "can_bus.h"

using namespace sc_core;

template <typename T>
can_bus<T>::can_bus(const sc_module_name nm): sc_module(nm)
		,Npeers("Npeers",1)
		,tx_in("tx_in",Npeers)
		,rx_out("rx_out",Npeers)
{
	for(unsigned int i = 0; i < tx_in.size(); i++) {
		tx_in[i].bind(*(new put_if_tagged(*this, &can_bus::put, i)));
	}
}


template <typename T>
void can_bus<T>::put(unsigned int id, const T & data) {
	for(unsigned int i = 0; i < rx_out.size(); i++) {
		rx_out[i]->put(data);
	}
}

template <typename T>
can_bus<T>::~can_bus() {
	for(unsigned int i = 0; i < tx_in.size(); i++) {	
		delete tx_in[i].get_interface();
	}
}

//XMSC_REGISTER_MODULE(auto_cadence_com::utils::vdefault::can_bus< unsigned char* >);