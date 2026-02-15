### Compiler Configurations ###
CROSS_COMPILE?=or1k-elf-
CFLAGS?=-O3
CFLAGS+=-g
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
SRC = ./src
CSOURCE += main.c
#CSOURCE += can_driver.c  
CTARGETS = $(CSOURCE:%.c=$(BUILDDIR)/%)

#INCLUDE_TARGET+=-IstlLib


############### Make Rules

lib: $(CTARGETS)

$(CTARGETS): $(BUILDDIR)/%: $(SRC)/%.c
	@mkdir -p $(dir $@)
	$(CC) $(INCLUDE_TARGET) $(CFLAGS) $(LIB_DIR) $< $(LIBS) -o $(BUILDDIR)/image.elf

clean:
	rm -rf $(BUILDDIR)
