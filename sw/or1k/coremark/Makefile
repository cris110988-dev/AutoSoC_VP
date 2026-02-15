### Compiler Configurations ###
CROSS_COMPILE?=or1k-elf-
CFLAGS?=-DSEED_METHOD=SEED_VOLATILE
CFLAGS+=-DPERFORMANCE_RUN=1
CFLAGS+=-DITERATIONS=100
CFLAGS+=-DFLAGS_STR="\"-O3 -mhard-mul -mhard-div -mhard-float -mdouble-float\""
CFLAGS+=-Wno-implicit-function-declaration
AS = $(CROSS_COMPILE)as
CC = $(CROSS_COMPILE)gcc
LD = $(CROSS_COMPILE)gcc

### List of Headers to be Included ###
INCLUDE_TARGET?=-I../bsp/board/generic_board
INCLUDE_TARGET+=-I../bsp/lib/include
# Drivers Headers
INCLUDE_TARGET+=-I../bsp/drivers/libdrivers/include
INCLUDE_TARGET+=-I./inc

### Configuration of BSP Static Libraries
LIB_DIR += -L../bsp/drivers/libdrivers
LIB_DIR += -L../bsp/lib
LIBS += -lsupport
LIBS += -ldrivers
LIBS += -lor1k

BUILDDIR=lib

############# C Source File
SRC_DIR = ./src
SRCS 		:= $(shell find $(SRC_DIR) -name '*.c' -o -name '*.cpp')
OBJS 		:= $(patsubst  $(SRC_DIR)/%, $(BUILDDIR)/%.o, $(basename $(SRCS)))

#INCLUDE_TARGET+=-IstlLib


############### Make Rules
$(BUILDDIR)/.d:
	@mkdir -p $(dir $@)
	@touch $@

$(BUILDDIR)/%.o: $(SRC_DIR)/%.c $(BUILDDIR)/.d
	$(CC) -c $(INCLUDE_TARGET) $(CFLAGS) $(LIB_DIR) $< $(LIBS) -o $@

lib: $(OBJS)
	$(CC) $(INCLUDE_TARGET) $(LIB_DIR) $^ $(LIBS) -o $(BUILDDIR)/image.elf


clean:
	rm -rf $(BUILDDIR)
