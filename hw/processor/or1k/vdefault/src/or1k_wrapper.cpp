// Copyright (c) 2025 Cadence Design Systems. All rights reserved, worldwide.
//         _
//       c a d e n c e
//
// Author: Cristopher Villegas // ernesto@cadence.com
//

#include "or1k_wrapper.h"

SC_HAS_PROCESS(or1k_wrapper);
or1k_wrapper::or1k_wrapper(const sc_core::sc_module_name nm) : sc_module(nm)
    ,cpu_out("cpu_out")
    ,irq(32)
    ,elffile("elffile", "app.or1k.elf")
    ,binary("binary", "app.or1k.bin")
    ,tracefile("tracelife", "tracefile")
    ,debugport("debugport", 0)
    ,memsize("memsize", 0x20000000)
    ,ninsns("ninsns", 0)
    ,dcsz("dcsz", 0) //DECODE_CACHE_OFF
    ,show_warn("show_warn", false)
    ,show_profile("show_profile", true)
    ,silent("silent", false)
{
    std::string name_in;
    for( unsigned i= 0; i<irq.size(); i++ ) {
        name_in = std::to_string(i);
        irq[i] = new sc_in<bool> (name_in.c_str());
    }
    mem_if = new memory_if(memsize, silent.get_value());
    mem_if->mem_out(cpu_out);

    or1k_cpu = new or1kiss::or1k(mem_if, get_dcsz_value(dcsz.get_value()));

    gettimeofday(&t1, NULL);

    unsigned int debug_port = debugport.get_value();
    if (debug_port != 0)
        debugger = new or1kiss::gdb(*or1k_cpu, debug_port);

    SC_METHOD(cpu_interrupt);
        for( unsigned i= 0; i<irq.size(); i++ )
            sensitive << *irq[i];

    SC_THREAD(cpu_run);
}

or1k_wrapper::~or1k_wrapper()
{
    if(show_profile.get_value())
        print_profile();
    delete mem_if;
    for (auto it = irq.begin(); it!=irq.end(); it++) delete *it;
    delete or1k_cpu;
    if (debugport.get_value() != 0)
        delete debugger;
}

void or1k_wrapper::cpu_run() {
    unsigned int nins_ns = ninsns.get_value();
    if (debugport.get_value() == 0) {
        SC_REPORT_INFO("OR1K CPU", "Running");
        if (nins_ns > 0)
            or1k_cpu->step(nins_ns);
        else
            or1k_cpu->run();
    } else {
        SC_REPORT_INFO("OR1K CPU", "Debugging");
        if (nins_ns > 0)
            debugger->step(nins_ns);
        else
            debugger->run();
    }
    wait(1, SC_NS);
    sc_core::sc_stop();
}

void or1k_wrapper::cpu_interrupt() {
    for( unsigned i= 0; i<irq.size(); i++ ) {
        if(irq[i]->event())
            or1k_cpu->interrupt(i, true);
    }
}

or1kiss::decode_cache_size or1k_wrapper::get_dcsz_value(const unsigned int value) {
    or1kiss::decode_cache_size val;
    switch (value) {
        case  0: val = or1kiss::DECODE_CACHE_OFF       ; break; // Decode cache disabled
        case  1: val = or1kiss::DECODE_CACHE_SIZE_1K   ; break; // Cache holding   1k entries
        case  2: val = or1kiss::DECODE_CACHE_SIZE_2K   ; break; // Cache holding   2k entries
        case  3: val = or1kiss::DECODE_CACHE_SIZE_4K   ; break; // Cache holding   4k entries
        case  4: val = or1kiss::DECODE_CACHE_SIZE_8K   ; break; // Cache holding   8k entries
        case  5: val = or1kiss::DECODE_CACHE_SIZE_16K  ; break; // Cache holding  16k entries
        case  6: val = or1kiss::DECODE_CACHE_SIZE_32K  ; break; // Cache holding  32k entries
        case  7: val = or1kiss::DECODE_CACHE_SIZE_64K  ; break; // Cache holding  64k entries
        case  8: val = or1kiss::DECODE_CACHE_SIZE_128K ; break; // Cache holding 128k entries
        case  9: val = or1kiss::DECODE_CACHE_SIZE_256K ; break; // Cache holding 256k entries
        case 10: val = or1kiss::DECODE_CACHE_SIZE_512K ; break; // Cache holding 512k entries
        case 11: val = or1kiss::DECODE_CACHE_SIZE_1M   ; break; // Cache holding   1M entries
        case 12: val = or1kiss::DECODE_CACHE_SIZE_2M   ; break; // Cache holding   2M entries
        case 13: val = or1kiss::DECODE_CACHE_SIZE_4M   ; break; // Cache holding   4M entries
        case 14: val = or1kiss::DECODE_CACHE_SIZE_8M   ; break; // Cache holding   8M entries
        case 15: val = or1kiss::DECODE_CACHE_SIZE_16M  ; break; // Cache holding  16M entries
        case 16: val = or1kiss::DECODE_CACHE_SIZE_32M  ; break; // Cache holding  32M entries
        case 17: val = or1kiss::DECODE_CACHE_SIZE_64M  ; break; // Cache holding  64M entries
        case 18: val = or1kiss::DECODE_CACHE_SIZE_128M ; break; // Cache holding 128M entries
        case 19: val = or1kiss::DECODE_CACHE_SIZE_256M ; break; // Cache holding 256M entries
        default: val = or1kiss::DECODE_CACHE_OFF       ; break;
    }
    return val;
}
void or1k_wrapper::print_profile() {
    try {
        gettimeofday(&t2, NULL);
        double t = (t2.tv_sec - t1.tv_sec) + (t2.tv_usec - t1.tv_usec) * 1e-6;
        double mips     = or1k_cpu->get_num_instructions() / t / 1e6;
        double duration = or1k_cpu->get_num_cycles() / (double)or1k_cpu->get_clock();

        std::stringstream ss;

        SC_REPORT_INFO("OR1K CPU", "simulation exit\n");
        ss << "# cycles       : " << or1k_cpu->get_num_cycles();
        SC_REPORT_INFO("OR1K CPU", ss.str().c_str()); ss.str(std::string());
        ss << "# instructions : " << or1k_cpu->get_num_instructions();
        SC_REPORT_INFO("OR1K CPU", ss.str().c_str()); ss.str(std::string());
        ss << "# dcc hit rate : " << or1k_cpu->get_decode_cache_hit_rate();
        SC_REPORT_INFO("OR1K CPU", ss.str().c_str()); ss.str(std::string());
        ss << "# sim duration : " << duration << " seconds";
        SC_REPORT_INFO("OR1K CPU", ss.str().c_str()); ss.str(std::string());
        ss << "# sim speed    : " << mips << " MIPS";
        SC_REPORT_INFO("OR1K CPU", ss.str().c_str()); ss.str(std::string());
        ss << "# time taken   : " << t << " seconds";
        SC_REPORT_INFO("OR1K CPU", ss.str().c_str()); ss.str(std::string());
        SC_REPORT_INFO("OR1K CPU", "EXIT_SUCCESS");

    } catch (std::exception& ex) {
        fputs(ex.what(), stderr);
        fputs("\n", stderr);
        SC_REPORT_INFO("OR1K CPU", "EXIT_FAILURE");
    }
}

void or1k_wrapper::end_of_elaboration() {
    std::string elf_file = elffile.get_value();
    if (elf_file.compare("app.or1k.elf") != 0)
    {
        SC_REPORT_INFO("OR1K CPU", "Load");
        elf = std::make_shared<or1kiss::elf>(elf_file);
        elf->load(mem_if, true);
    }
    
    std::string bin = binary.get_value();
    if (bin.compare("app.or1k.bin") != 0) {
        SC_REPORT_INFO("OR1K CPU", "Binary");
        mem_if->load(bin.c_str());
    }

    std::string tf = tracefile.get_value();
    if (tf.compare("tracefile") != 0) {
        SC_REPORT_INFO("OR1K CPU", "Tracefile");
        or1k_cpu->trace(tf);
    }

    if (debugport.get_value() != 0) {
        SC_REPORT_INFO("OR1K CPU", "Debugger");
        if (elf)
            debugger->set_elf(elf.get());
        debugger->show_warnings(show_warn.get_value());
    }
}

