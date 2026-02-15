# Copyright (c) 2025 Cadence Design Systems. All rights reserved, worldwide.
#         _
#       c a d e n c e
#
# Author: Cristopher Villegas // ernesto@cadence.com
#
CXX				 = g++
COMPILE_ARGS     = -g -O3 -std=c++14
RUN_ARGS        +=
ADD_ARGS        +=
SRC             += ../src
SRC_TB          +=
INC				 = -I../inc
INC             += -I$(SYSTEMC_HOME)/include
INC				+= -I$(SC_CCI_HOME)/include
LIB             += -lpthread -lm -lelf
TOP             += terminal
RTL             +=
INC_MODELS      +=
LIB_MODELS      +=
LIB_MODELS_LL   +=

all: clean lib
.PHONY: all

lib:
	@echo 'Building target: $(TOP)'
	@echo 'Invoking: GCC C++ Linker'
	@mkdir -p $@; cd $@; $(CXX) -L${SYSTEMC_HOME}/lib -lsystemc -shared -fPIC $(LIB) $(COMPILE_ARGS) -o "lib$(TOP).o" $(INC) $(SRC)/*.cpp
	@echo 'Finished building target: $(TOP)'
	@echo ' '

clean:
	@rm -rf lib
.PHONY: clean
