# Copyright (c) 2025 Cadence Design Systems. All rights reserved, worldwide.
#         _
#       c a d e n c e
#
# Author: Cristopher Villegas // ernesto@cadence.com
#
TB_NAMES	:= hello_world canSelfTest xterm_test
TB_NAME 	:= $(word 2, $(TB_NAMES))

CORE_NAME           ?= core
PROCESSOR_MODEL     ?= or1k
PROCESSOR_VARIANT   ?= generic

# SW directories
# ARM core
OR1K_SW_DIR      ?= $(PROJECT_ROOT)/sw/or1k/$(TB_NAME)
ELF_FILE_OR1K    ?= $(OR1K_SW_DIR)/lib/image.elf

#/sprt/workspace/ernesto/rtems_examples/autosoc/o-optimize/autosoc.exe
#/sprt/workspace/ernesto/rtems_examples/stlDevel/o-optimize/stlExec.exe
#$(OR1K_SW_DIR)/lib/image.elf

export ELF_OR1K = $(ELF_FILE_OR1K)

# further, user added content
RUN_ARGS 	    += -O3 -g -std=c++14
ADD_ARGS        += -DELF_FILE_OR1K="\"$(ELF_FILE_OR1K)\""
SRC             += ./src
SRC_TB          +=
INC_TB          +=
LIB				+=
INC				+= -I./inc
INC				+= -I$(SYSTEMC_HOME)/include
INC				+= -I$(SC_CCI_HOME)/include
RUN				+= ./run

#Utilities
INC_MODELS      += -I$(PROJECT_ROOT)/hw/processor/or1k/vdefault/inc
INC_MODELS      += -I$(PROJECT_ROOT)/hw/utils/memory/vdefault/inc
INC_MODELS      += -I$(PROJECT_ROOT)/hw/peripheral/uart/vdefault/inc
INC_MODELS      += -I$(PROJECT_ROOT)/hw/utils/terminal/vdefault/inc
INC_MODELS      += -I$(PROJECT_ROOT)/hw/peripheral/can/vdefault/inc
INC_MODELS      += -I$(PROJECT_ROOT)/hw/utils/crouter/vdefault/inc
INC_MODELS      += -I$(PROJECT_ROOT)/hw/utils/interrupt_generator/vdefault/inc
LIB_MODELS      += $(PROJECT_ROOT)/hw/processor/or1k/vdefault/lib/libor1k_wrapper.o
LIB_MODELS      += $(PROJECT_ROOT)/hw/utils/memory/vdefault/lib/libmemory.o
LIB_MODELS      += $(PROJECT_ROOT)/hw/peripheral/uart/vdefault/lib/libuart.o
LIB_MODELS      += $(PROJECT_ROOT)/hw/utils/terminal/vdefault/lib/libterminal.o
LIB_MODELS      += $(PROJECT_ROOT)/hw/peripheral/can/vdefault/lib/libcan.o
LIB_MODELS      += $(PROJECT_ROOT)/hw/utils/crouter/vdefault/lib/libcrouter.o
LIB_MODELS      += $(PROJECT_ROOT)/hw/utils/interrupt_generator/vdefault/lib/libintgen.o

lib:
	@mkdir -p $(RUN) 
	@$(CXX) $(RUN_ARGS) $(ADD_ARGS) -o "$(RUN)/autosoc" -L${SYSTEMC_HOME}/lib -lsystemc -L$(SC_CCI_HOME)/lib64 -lcci $(LIB) $(LIB_MODELS) $(INC_MODELS) $(INC) $(SRC)/sc_main.cpp 
.PHONY: lib

run: lib
	@$(RUN)/autosoc
.PHONY: run

clean:
	@rm -rf $(RUN)
.PHONY: clean