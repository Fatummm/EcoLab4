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
TARGET ?= 1
DEBUG ?= 0

ifeq ($(TARGET), 1)
OUT_TARGET = lib81589BFED0B84B1194524BEE623E1838.a
ifeq ($(DEBUG), 1)
CONFIG_TARGET = StaticDebug
CCFLAGS_TARGET = -Wall -g -DECO_LIB
LDFLAGS_TARGET =
ARCH_TARGET = arm64-v8a
else
CONFIG_TARGET = StaticRelease
CCFLAGS_TARGET = -DECO_LIB
LDFLAGS_TARGET =
ARCH_TARGET = arm64-v8a
endif
else
OUT_TARGET = 81589BFED0B84B1194524BEE623E1838.so
ifeq ($(DEBUG), 1)
CONFIG_TARGET = DynamicDebug
CCFLAGS_TARGET = -Wall -fPIC -g -DECO_DLL
LDFLAGS_TARGET = -shared
ARCH_TARGET = arm64-v8a
else
CONFIG_TARGET = DynamicRelease
CCFLAGS_TARGET = -fPIC -DECO_DLL
LDFLAGS_TARGET = -shared
ARCH_TARGET = arm64-v8a
endif
endif

AR = $(CROSS_COMPILE)gcc-ar
SRC_DIR = ../../../SourceFiles
OUT_DIR = ../../../BuildFiles/EcoOS/$(ARCH_TARGET)/$(CONFIG_TARGET)
OBJ_DIR = build/$(CONFIG_TARGET)

INC = -I../../../HeaderFiles -I../../../SharedFiles \
      -I$(ECO_FRAMEWORK)/Eco.Core1/SharedFiles -I$(ECO_FRAMEWORK)/Eco.MemoryManager1/SharedFiles
CCFLAGS = $(CCFLAGS_TARGET) -std=gnu11 -mcpu=cortex-a53 -ffreestanding -fno-builtin \
          -fno-strict-aliasing -mstrict-align -mgeneral-regs-only -mno-outline-atomics \
          -Os -g -Wall -Wextra -Wno-unused-parameter -DECO_OS -DECO_BCM283X -DECO_AARCH64 -DUGUID_UTILITY

SRC = CEcoMemoryAllocator1Lab.c CEcoMemoryManager1Lab.c CEcoMemoryManager1LabFactory.c
OBJ = $(addprefix $(OBJ_DIR)/,$(SRC:.c=.o))
OUT = $(OUT_DIR)/$(OUT_TARGET)

.PHONY: all clean
all: $(OUT)

$(OUT_DIR) $(OBJ_DIR):
ifeq ($(OS), Windows_NT)
	@if not exist "$(subst /,$(SLASH),$@)" mkdir "$(subst /,$(SLASH),$@)"
else
	@$(MKDIR) "$@"
endif

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c Makefile | $(OBJ_DIR)
	$(CC) $(INC) $(CCFLAGS) -MMD -MP -c $< -o $@

$(OUT): $(OBJ) | $(OUT_DIR)
ifeq ($(TARGET), 1)
	$(AR) rcs $@ $(OBJ)
else
	$(CC) -nostdlib $(LDFLAGS_TARGET) -o $@ $(OBJ)
endif

clean:
	$(RM) $(subst /,$(SLASH),$(OBJ) $(OBJ:.o=.d) $(OUT))

-include $(OBJ:.o=.d)
