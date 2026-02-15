# further, user added content
CXX				 = g++
COMPILE_ARGS     = -g -O3 -DNDEBUG -Wall -Werror -std=c++14
RUN_ARGS        +=
ADD_ARGS        +=
SRC             += ../src
SRC_TB          +=
INC				+= -I../inc
INC				+= -I$(SC_CCI_HOME)/include
INC             += -I$(SYSTEMC_HOME)/include
INC_TB 		    +=
LIB             += -lpthread -lm -lelf
TOP             += crouter
RTL             +=
INC_MODELS      +=
LIB_MODELS      +=
LIB_MODELS_LL   +=

.PHONY: all
all: clean lib

lib:
	@echo 'Building target: $(TOP)'
	@echo 'Invoking: GCC C++ Linker'
	@mkdir -p $@; cd $@; $(CXX) -L${SYSTEMC_HOME}/lib -lsystemc -shared -fPIC $(LIB) $(COMPILE_ARGS) -o "lib$(TOP).o" $(INC) $(SRC)/*.cpp
	@echo 'Finished building target: $(TOP)'
	@echo ' '

.PHONY: clean
clean:
	@rm -rf lib