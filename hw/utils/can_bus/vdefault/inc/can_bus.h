// Copyright (c) 2021 Cadence Design Systems. All rights reserved, worldwide.
// Author: Cristopher Villegas / ernesto@cadence.com
//
#pragma once

#include <systemc.h>
#include <tlm.h>
#include <string>
#include <cci_configuration>

using namespace cci;

template <typename T>
class can_bus
	: public sc_core::sc_module {
private:
  cci_param<unsigned int, CCI_IMMUTABLE_PARAM> Npeers;

public:
   class put_if_tagged
       : public sc_object
       , public virtual tlm::tlm_blocking_put_if<T> {
   public:
     typedef void (can_bus::*func_ptr)(unsigned int, const T &);

     put_if_tagged(can_bus& mod, func_ptr cb, unsigned int id): m_mod(mod)
            ,m_put_ptr(cb)
            ,m_id(id) {
         assert(m_put_ptr);
     }

     ~put_if_tagged();

     void put(const T &);

    private:
     can_bus& m_mod;
     func_ptr m_put_ptr;
     unsigned int m_id;
  };

  // Input Ports
  sc_vector< sc_export< tlm::tlm_blocking_put_if<T> > > tx_in;
  // Output Ports
  sc_vector< sc_port< tlm::tlm_blocking_put_if<T> > > rx_out;

  can_bus(const sc_core::sc_module_name nm);
  ~can_bus();

  void put(unsigned int, const T &);

};