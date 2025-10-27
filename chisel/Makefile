BUILD_DIR=$(NPC_HOME)/vsrc

TOPNAME=barrelShifter

test:
	./mill -i main.test.testOnly $(TOPNAME).$(TOPNAME)Spec

verilog:
	$(call git_commit, "generate verilog")
	mkdir -p $(BUILD_DIR)
	./mill -i main.runMain $(TOPNAME).$(TOPNAME)Elaborate

help:
	./mill -i main.runMain Elaborate --help

reformat:
	./mill -i __.reformat

checkformat:
	./mill -i __.checkFormat

bsp:
	./mill -i mill.bsp.BSP/install

idea:
	./mill -i mill.idea.GenIdea/idea

.PHONY: test verilog reformat checkformat bsp idea

include ../Makefile
