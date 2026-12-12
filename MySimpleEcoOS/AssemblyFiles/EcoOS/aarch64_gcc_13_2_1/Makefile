ECO_FRAMEWORK ?= ../../../../../Dev/Eco.Framework
ECO_TOOLCHAIN ?= ../../../../../Dev/toolchain

ifeq ($(OS), Windows_NT)
	#WINDOWS USE THESE DEFINITIONS
	RM = -del /Q /F
	MKDIR = mkdir
	SLASH = \\
	TOOLCHAIN = $(ECO_TOOLCHAIN)$(SLASH)eco-aarch64-none-elf-gcc-13.2.0-windows-x86_64$(SLASH)bin$(SLASH)
	TOOL = aarch64-none-elf-
else
	UNAME_S := $(shell uname -s)
	UNAME_M := $(shell uname -m)
	ifeq ($(UNAME_S),Darwin)
		# MACOS USE THESE DEFINITIONS
		RM = -rm -f
		MKDIR = mkdir -p
		SLASH = /
		TOOL = aarch64-none-elf-
		ifeq ($(UNAME_M),arm64)
			TOOLCHAIN = $(ECO_TOOLCHAIN)$(SLASH)xpack-aarch64-none-elf-gcc-13.2.1-1.1$(SLASH)bin$(SLASH)
		else
			TOOLCHAIN = $(ECO_TOOLCHAIN)$(SLASH)eco-aarch64-none-elf-gcc-13.2.0-macos-x86_64$(SLASH)bin$(SLASH)
		endif
	else
		# LINUX / WSL USE THESE DEFINITIONS
		RM = -rm -f
		MKDIR = mkdir -p
		SLASH = /
		TOOLCHAIN = $(ECO_TOOLCHAIN)$(SLASH)eco-aarch64-none-elf-gcc-13.2.0-linux-x86_64$(SLASH)bin$(SLASH)
		TOOL = aarch64-none-elf-
	endif
endif

CROSS_COMPILE ?= $(if $(wildcard $(TOOLCHAIN)$(TOOL)gcc*),$(TOOLCHAIN)$(TOOL),$(TOOL))
CC = $(CROSS_COMPILE)gcc
OBJCOPY = $(CROSS_COMPILE)objcopy
OBJDUMP = $(CROSS_COMPILE)objdump
NM = $(CROSS_COMPILE)nm

SRC_DIR = ../../../SourceFiles
COMPONENT = ../../../../Eco.MemoryManager1Lab
TEST_DIR = $(COMPONENT)/UnitTestFiles
RELEASE = BuildFiles/EcoOS/arm64-v8a/StaticRelease

INC = -I$(TEST_DIR) -I$(COMPONENT)/SharedFiles \
      -I$(ECO_FRAMEWORK)/Eco.Core1/SharedFiles -I$(ECO_FRAMEWORK)/Eco.MemoryManager1/SharedFiles \
      -I$(ECO_FRAMEWORK)/Eco.InterfaceBus1/SharedFiles -I$(ECO_FRAMEWORK)/Eco.VFB1/SharedFiles \
      -I$(ECO_FRAMEWORK)/Eco.IPCC.Mailbox1/SharedFiles
CFLAGS = -std=gnu11 -mcpu=cortex-a53 -ffreestanding -fno-builtin -fno-strict-aliasing \
         -mstrict-align -mgeneral-regs-only -mno-outline-atomics -Os -g -Wall -Wextra -Wno-unused-parameter \
         -DECO_LIB -DECO_OS -DECO_AARCH64 -DECO_BCM283X -DUGUID_UTILITY

LIB = $(COMPONENT)/$(RELEASE)/lib81589BFED0B84B1194524BEE623E1838.a \
      $(ECO_FRAMEWORK)/Eco.InterfaceBus1/$(RELEASE)/lib00000000000000000000000042757331.a \
      $(ECO_FRAMEWORK)/Eco.VFB1/$(RELEASE)/lib939B1DCDB6404F7D9C072291AF252188.a \
      $(ECO_FRAMEWORK)/Eco.IPCC.Mailbox1/$(RELEASE)/libF10BC39A4F2143CF8A1E104650A2C302.a
IMGFILE = kernel8.img
LINKERFILE = startup.ld
PISTART = $(SRC_DIR)/entry.S
LIST = kernel.list
MAP = kernel.map
OBJDIR = build
OBJ = $(OBJDIR)/MySimpleEcoOS.o $(OBJDIR)/FibonacciTest.o $(OBJDIR)/ACOMTest.o $(OBJDIR)/entry.o
vpath %.c $(SRC_DIR) $(TEST_DIR)

.PHONY: Pi3-64 all clean
Pi3-64: $(IMGFILE) $(LIST) $(MAP)
all: Pi3-64

$(OBJDIR):
	@$(MKDIR) "$@"

$(OBJDIR)/%.o: %.c Makefile | $(OBJDIR)
	$(CC) $(INC) $(CFLAGS) -MMD -MP -c $< -o $@

$(OBJDIR)/entry.o: $(PISTART) Makefile | $(OBJDIR)
	$(CC) -mcpu=cortex-a53 -c $< -o $@

kernel.elf: $(OBJ) $(LIB) $(LINKERFILE)
	$(CC) -nostdlib -static -Wl,-T,$(LINKERFILE) -o $@ $(OBJ) -Wl,--start-group $(LIB) -Wl,--end-group

$(IMGFILE): kernel.elf
	$(OBJCOPY) -O binary $< $@

$(LIST): kernel.elf
	$(OBJDUMP) -g $< > $@

$(MAP): kernel.elf
	$(NM) -n $< > $@

clean:
	$(RM) $(subst /,$(SLASH),$(OBJ) $(OBJ:.o=.d) $(IMGFILE) kernel.elf $(LIST) $(MAP))

-include $(OBJ:.o=.d)
