// Copyright (c) 2025 Cadence Design Systems. All rights reserved, worldwide.
//         _
//       c a d e n c e
//
// Author: Cristopher Villegas // ernesto@cadence.com
//

#include <systemc>
#include <sstream>
#include <tlm>
#include <string>
#include <cci_configuration>
#include <memory_if.h>

using namespace cci;

class or1k_wrapper : public sc_core::sc_module {
public:
    or1k_wrapper(const sc_core::sc_module_name);
    ~or1k_wrapper();
    
    tlm::tlm_initiator_socket<32> cpu_out;

    // Interruption inputs
    std::vector< sc_in<bool>* > irq;

private:
    cci_param<std::string, CCI_IMMUTABLE_PARAM > elffile;
    cci_param<std::string, CCI_IMMUTABLE_PARAM > binary;
    cci_param<std::string, CCI_IMMUTABLE_PARAM > tracefile;
    cci_param<unsigned int, CCI_IMMUTABLE_PARAM > debugport;
    cci_param<unsigned int, CCI_IMMUTABLE_PARAM > memsize;
    cci_param<unsigned int, CCI_IMMUTABLE_PARAM > ninsns;
    cci_param<unsigned int, CCI_IMMUTABLE_PARAM > dcsz;
    cci_param<bool, CCI_IMMUTABLE_PARAM > show_warn;
    cci_param<bool, CCI_IMMUTABLE_PARAM > show_profile;
    cci_param<bool, CCI_IMMUTABLE_PARAM > silent;

    memory_if* mem_if;
    or1kiss::or1k* or1k_cpu;
    or1kiss::gdb* debugger;
    std::shared_ptr<or1kiss::elf> elf;

    timeval t1, t2;
    void print_profile();
    or1kiss::decode_cache_size get_dcsz_value(const unsigned int);
    void cpu_run();
    void cpu_interrupt();
    
protected:
    void end_of_elaboration();
};