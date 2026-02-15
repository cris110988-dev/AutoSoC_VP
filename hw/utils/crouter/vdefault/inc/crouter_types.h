#pragma once

#include <systemc>

using namespace std;


const unsigned int EXT_ROM_BASE_ADDR  = 0x00000000;
const unsigned int EXT_ROM_SIZE       = 0x1FFFFFFF;
const unsigned int EXT_ROM_INDEX      = 0;
const unsigned int EXT_RAM_BASE_ADDR  = 0x20000000;
const unsigned int EXT_RAM_SIZE       = 0x1FFFFFFF;
const unsigned int EXT_RAM_INDEX      = 1;
const unsigned int UART_BASE_ADDR     = 0x90000000;
const unsigned int UART_SIZE          = 0xFF;
const unsigned int UART_INDEX         = 2;
const unsigned int CAN_BASE_ADDR      = 0x9F000000;
const unsigned int CAN_SIZE           = 0xF00000;
const unsigned int CAN_INDEX          = 3;
const unsigned int INTGEN_BASE_ADDR   = 0xE1000000;
const unsigned int INTGEN_SIZE        = 0x8;
const unsigned int INTGEN_INDEX       = 4;