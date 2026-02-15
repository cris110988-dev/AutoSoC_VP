# further, user added content
CXX				 = g++
COMPILE_ARGS     = -g -O3 -DNDEBUG -Wall -Werror -std=gnu++17
RUN_ARGS        +=
ADD_ARGS        +=
SRC             += ../src
SRC_TB          +=
INC				 = -I../inc
INC             += -I$(SYSTEMC_HOME)/include
INC 		    += -I$(PROJECT_ROOT)/hw/processor/or1k/vdefault/inc
INC 		    += -I$(PROJECT_ROOT)/hw/platform/inc
LIB             += -lpthread -lm -lelf
TOP             += memory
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
