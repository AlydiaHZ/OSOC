TOPNAME = npc
NXDC_FILES = constr/$(TOPNAME).nxdc
INC_PATH ?=

BUILD_DIR = ./build
OBJ_DIR = $(BUILD_DIR)/obj_dir
BIN = $(BUILD_DIR)/$(TOPNAME)
INC_PATH += $(NPC_HOME)/include
INC_PATH += $(NPC_HOME)/tools/capstone/repo/include
$(shell mkdir -p $(BUILD_DIR))
$(shell mkdir -p $(BUILD_DIR)/logs)
$(shell touch $(BUILD_DIR)/logs/npc-log.txt)

include .config

VERILATOR = verilator
VERILATOR_COVERAGE = verilator_coverage

VERILATOR_CFLAGS += -MMD
VERILATOR_CFLAGS += --build
VERILATOR_CFLAGS += -cc
VERILATOR_CFLAGS += -O3
VERILATOR_CFLAGS += --x-initial fast
VERILATOR_CFLAGS += --noassert
VERILATOR_CFLAGS += -output-split 15000
VERILATOR_CFLAGS += $(if $(CONFIG_TRACE_WAVE),--trace-fst)

IMG ?= $(abspath ./resource/test.bin)
ELF ?= $(abspath ./resource/test.elf)
DIF ?= $(NEMU_HOME)/build/riscv32-nemu-interpreter-so
LOG ?= $(abspath $(BUILD_DIR)/logs/npc-log.txt)
#BATCH ?= -b
BIN_OPTIONS += $(BATCH) -i $(IMG) -l $(LOG) -e $(ELF) -d $(DIF)

ifeq ($(CONFIG_NVBOARD), y)
# rules for NVBoard
include $(NVBOARD_HOME)/scripts/nvboard.mk

# constraint file
SRC_AUTO_BIND = $(abspath $(BUILD_DIR)/$(TOPNAME)_auto_bind.cpp)
$(SRC_AUTO_BIND): $(NXDC_FILES)
	python3 $(NVBOARD_HOME)/scripts/auto_pin_bind.py $^ $@

CSRCS += $(SRC_AUTO_BIND)
endif

# project source
VSRCS = $(shell cat ./vsrc/$(TOPNAME)/filelist.f | sed 's|^|./vsrc/$(TOPNAME)/|' | xargs realpath)
CSRCS = $(shell find $(abspath ./csrc) -name "*.cpp")
CSRCS += $(shell find $(abspath ./csrc) -name "*.c")


# Include rules for menuconfig
include $(NPC_HOME)/scripts/config.mk

INCFLAGS = $(addprefix -I, $(INC_PATH))
CXXFLAGS += $(INCFLAGS) -DTOP_NAME="\"V$(TOPNAME)\"" -fmacro-prefix-map=$(abspath .)=src
LDFLAGS += -lreadline

$(BIN): $(VSRCS) $(CSRCS) $(NVBOARD_ARCHIVE)
	@mkdir -p $(OBJ_DIR)
	$(VERILATOR) $(VERILATOR_CFLAGS) \
    	--top-module top $^ \
    	$(addprefix -CFLAGS , $(CXXFLAGS)) $(addprefix -LDFLAGS , $(LDFLAGS)) \
    	--Mdir $(OBJ_DIR) --exe -o $(abspath $(BIN))

clean:
	-rm -rf $(BUILD_DIR)

sim: $(BIN)
	$(call git_commit, "sim RTL") # DO NOT REMOVE THIS LINE!!!
	@$^ $(BIN_OPTIONS)

.PHONY: verilog checkformat clean lint sim

include ../Makefile
