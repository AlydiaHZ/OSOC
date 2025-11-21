# 如果要跑 projectn 的实验内容, 请在下方加上 projectn.
MODULENAME?=
TOPNAME?=npc

BUILD_DIR=$(NPC_HOME)/vsrc

test:
	./mill -i main.test.testOnly $(MODULENAME)$(TOPNAME).$(TOPNAME)Spec

verilog:
	$(call git_commit, "generate verilog")
	mkdir -p $(BUILD_DIR)
	./mill -i main.runMain $(MODULENAME)$(TOPNAME).$(TOPNAME)Elaborate
	@echo "DataMemory.sv" >> $(NPC_HOME)/vsrc/npc/filelist.f
	@echo "InstMemory.sv" >> $(NPC_HOME)/vsrc/npc/filelist.f
	@echo "SystemInterface.sv" >> $(NPC_HOME)/vsrc/npc/filelist.f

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

count-code:
	@find . -name "*.scala" -type f -exec cat {} + | wc -l


include ../Makefile
