// Copyright (c) 2025 Cadence Design Systems. All rights reserved, worldwide.
//         _
//       c a d e n c e
//
// Author: Cristopher Villegas / ernesto@cadence.com
//
#pragma once
#include <systemc.h>

class can_register_bank: public sc_object {
public:
  /* Control and Mode Registers */
  sc_uint<1> reset_mode = 1;              // Mode[0]
  sc_uint<4> control;                     // Mode Basic
  sc_uint<4> modes;                       // Modes PeliCAN

  /* Command register */
  sc_uint<5> command;

  /* Status register */
  sc_uint<8> status;

  // Interrupt status: PeliCAN mode
  sc_uint<1> bus_error_int;               // IR7
  sc_uint<1> arbitration_lost_int;        // IR6
  sc_uint<1> error_passive_int;           // IR5

  // Interrupt status: Basic & PeliCAN modes
  sc_uint<1> wake_up_int;                 // IR4
  sc_uint<1> data_overrun_int;            // IR3
  sc_uint<1> error_int;                   // IR2
  sc_uint<1> transmit_int;                // IR1
  sc_uint<1> receive_int;                 // IR0

  /* Interrupt enable extended mode */
  sc_uint<8> int_en;

  /* Acceptance code register */
  sc_uint<8> acceptance_code_0;

  /* Begin EXTENDED mode */
  sc_uint<8> acceptance_code_1; 
  sc_uint<8> acceptance_code_2; 
  sc_uint<8> acceptance_code_3;
  /* End EXTENDED mode */

  /* Acceptance mask register */
  sc_uint<8> acceptance_mask_0;

  /* Begin EXTENDED mode */
  sc_uint<8> acceptance_mask_1; 
  sc_uint<8> acceptance_mask_2; 
  sc_uint<8> acceptance_mask_3;
  /* End EXTENDED mode */

  /* Bus timing 0*/
  sc_uint<8> bus_timing_0;

  /* Bus timing 0*/
  sc_uint<8> bus_timing_1;

  /* Tx data registers. Holding identifier (basic mode), tx frame information (extended mode) and data */
  sc_uint<8> tx_frame_info;
  sc_uint<8> tx_id1;
  sc_uint<8> tx_id2;
  sc_uint<8> tx_id3;
  sc_uint<8> tx_id4;
  sc_uint<8> tx_data[8];

  /* Frame format */
  sc_uint<1> frame_format;               // EFF = 1 / SFF = 0

  /*Rx data registers*/
  sc_uint<8>* rx_frame_info;
  sc_uint<8>* rx_id1;
  sc_uint<8>* rx_id2;
  sc_uint<8>* rx_id3;
  sc_uint<8>* rx_id4;
  sc_uint<8>* rx_data; // [8]

  /* Extended mode registers */

  /* Arbitration Lost Capture Register */
  sc_uint<1> arbitration_lost_capture;

  /* Error Code Capture Register */
  sc_uint<8> error_code_capture;

  /* Error Warning Limit register */
  sc_uint<8> error_warning_limit;

  /* Rx Error Counter register */
  sc_uint<8> rx_err_cnt;

  /* Tx Error Counter register */
  sc_uint<8> tx_err_cnt;

  /* Tx Buffer */
  
  /* Rx Buffer */

  /* Rx message counter */
  sc_uint<8> rx_msg_cnt;

  /* Rx buffer start address */
  sc_uint<8> rx_buf_start_addr;

  /* Clock divider register */
  sc_uint<3> clock_divider;               // CLKDIV       [2:0]
  sc_uint<1> clock_off;                   // clock_off    [3]
  sc_uint<1> rx_int_en;                   // RXINTEN      [5]
  sc_uint<1> cbp;                         // CBP          [6]
  sc_uint<1> mode_pelican;                // Mode PeliCAN [7]

  can_register_bank(const char*);
  
  ~can_register_bank();
  
};