TOPNAME = top
NXDC_FILES = constr/$(TOPNAME).nxdc
INC_PATH ?=

VERILATOR = verilator
VERILATOR_COVERAGE = verilator_coverage

VERILATOR_CFLAGS += -MMD
VERILATOR_CFLAGS += --build
VERILATOR_CFLAGS += -cc
VERILATOR_CFLAGS += -Wall
VERILATOR_CFLAGS += -O3 --x-initial fast
VERILATOR_CFLAGS += --noassert
VERILATOR_CFLAGS += --trace-fst
#VERILATOR_CFLAGS += --coverage

BUILD_DIR = ./build
OBJ_DIR = $(BUILD_DIR)/obj_dir
BIN = $(BUILD_DIR)/$(TOPNAME)

default: $(BIN)

$(shell mkdir -p $(BUILD_DIR))

# constraint file
SRC_AUTO_BIND = $(abspath $(BUILD_DIR)/auto_bind.cpp)
$(SRC_AUTO_BIND): $(NXDC_FILES)
	python3 $(NVBOARD_HOME)/scripts/auto_pin_bind.py $^ $@

# project source
VSRCS = $(shell find $(abspath ./vsrc) -name "*.v")
CSRCS = $(shell find $(abspath ./csrc) -name "*.c" -or -name "*.cc" -or -name "*.cpp")
CSRCS += $(SRC_AUTO_BIND)

# rules for NVBoard
include $(NVBOARD_HOME)/scripts/nvboard.mk

INCFLAGS = $(addprefix -I, $(INC_PATH))
CXXFLAGS += $(INCFLAGS) -DTOP_NAME="\"V$(TOPNAME)\""

$(BIN): $(VSRCS) $(CSRCS) $(NVBOARD_ARCHIVE)
	@rm -rf $(OBJ_DIR)
	$(VERILATOR) $(VERILATOR_CFLAGS) \
		--top-module $(TOPNAME) $^ \
		$(addprefix -CFLAGS , $(CXXFLAGS)) $(addprefix -LDFLAGS , $(LDFLAGS)) \
		--Mdir $(OBJ_DIR) --exe -o $(abspath $(BIN))

clean:
	-rm -rf $(VERILOG_DIR)
	-rm -rf $(BUILD_DIR)

lint:
	$(VERILATOR) --lint-only -Wall $(VSRCS)

verilog:
	$(call git_commit, "generate verilog")
	mill -i $chisel.runMain Elaborate --target-dir $(VERILOG_DIR)

sim: $(BIN)
	$(call git_commit, "sim RTL") # DO NOT REMOVE THIS LINE!!!
	$(MAKE) lint
	@$^

.PHONY: test verilog help reformat checkformat clean lint

include ../Makefile
