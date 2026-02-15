# -*- Mode: makefile; tab-width: 4; -*-        
# ********************************************************************
#  Copyright (c) 2025 Cadence Design System. All rights reserved.
# ********************************************************************/
TB_NAMES	:= hello_world canSelfTest xterm_test
TB_NAME 	:= $(word 3, $(TB_NAMES))

CORE_NAME           ?= core
PROCESSOR_MODEL     ?= or1k
PROCESSOR_VARIANT   ?= generic

# SW directories
# ARM core
OR1K_SW_DIR      ?= $(PROJECT_ROOT)/sw/or1k/$(TB_NAME)
ELF_FILE_OR1K    ?= $(OR1K_SW_DIR)/lib/image.elf

export ELF_OR1K = $(ELF_FILE_OR1K)

CONF_PPP_D += -DELF_FILE_OR1K=$(ELF_FILE_OR1K)

# further, user added content
RUN_ARGS 	    += -O3 -g -std=c++14
ADD_ARGS        +=
SRC             += ./src
SRC_TB          +=
INC_TB          +=
LIB				+=
INC				+= -I./inc
INC				+= -I$(SYSTEMC_HOME)/include
INC				+= -I$(SC_CCI_HOME)/include
RUN				+= ./run

#Utilities
INC_MODELS      += -I$(PROJECT_ROOT)/hw/processor/or1k/v_original/inc
INC_MODELS      += -I$(PROJECT_ROOT)/hw/utils/memory/v_original/inc
LIB_MODELS      += $(PROJECT_ROOT)/hw/processor/or1k/v_original/lib/libor1kiss.o
LIB_MODELS      += $(PROJECT_ROOT)/hw/utils/memory/v_original/lib/libmemory.o

lib:
	@mkdir -p $(RUN) 
	@$(CXX) $(RUN_ARGS) -o "$(RUN)/or1kiss" -L${SYSTEMC_HOME}/lib -lsystemc -L$(SC_CCI_HOME)/lib64 -lcci $(LIB) $(LIB_MODELS) $(INC_MODELS) $(INC) $(SRC)/sc_main.cpp 
.PHONY: lib

run: lib
	@$(RUN)/or1kiss -e $(ELF_FILE_OR1K)
.PHONY: run

clean:
	@rm -rf $(RUN)
.PHONY: clean