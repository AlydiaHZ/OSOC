TOPNAME = npc
NXDC_FILES = constr/$(TOPNAME).nxdc
INC_PATH ?=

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

BUILD_DIR = ./build
OBJ_DIR = $(BUILD_DIR)/obj_dir
BIN = $(BUILD_DIR)/$(TOPNAME)
INC_PATH += $(NPC_HOME)/include

$(shell mkdir -p $(BUILD_DIR))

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


# Include rules for menuconfig
include $(NPC_HOME)/scripts/config.mk

INCFLAGS = $(addprefix -I, $(INC_PATH))
CXXFLAGS += $(INCFLAGS) -DTOP_NAME="\"V$(TOPNAME)\""

$(BIN): $(VSRCS) $(CSRCS) $(NVBOARD_ARCHIVE)
	@mkdir -p $(OBJ_DIR)
	@echo "=== Start compiling $(TOPNAME) ==="
	@start_time=$$(date +%s); \
	$(VERILATOR) $(VERILATOR_CFLAGS) \
    	--top-module top $^ \
    	$(addprefix -CFLAGS , $(CXXFLAGS)) $(addprefix -LDFLAGS , $(LDFLAGS)) \
    	--Mdir $(OBJ_DIR) --exe -o $(abspath $(BIN)); \
	end_time=$$(date +%s); \
	echo "=== Compilation finished in $$((end_time-start_time)) seconds ==="

clean:
	-rm -rf $(BUILD_DIR)

sim: $(BIN)
	$(call git_commit, "sim RTL") # DO NOT REMOVE THIS LINE!!!
	@$^

.PHONY: verilog checkformat clean lint sim

include ../Makefile
