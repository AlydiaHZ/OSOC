#include <nvboard.h>
#include "Vtop.h"
#include "verilated_fst_c.h"
#include <csignal>
#include <cstdio>

#define TRACE_WAVE

static VerilatedContext *contextp = NULL;
static VerilatedFstC *tfp = NULL;
static Vtop *top = NULL;

// 定义引脚
void nvboard_bind_all_pins(Vtop * top);

void single_cycle() {
    top->clock = 0; top->eval();
    top->clock = 1; top->eval();
}

void sim_reset(int n) {
    top->reset = 1;
    while (n -- > 0) single_cycle();
    top->reset = 0;
}

void sim_start() {
    sim_reset(10);
    while (1) {
        nvboard_update();
        single_cycle();
    }
}

void sim_exit() {
    top->final();
    tfp->close();
}

int main(int argc, char **argv) {
    // 初始化 verilator
    contextp = new VerilatedContext();
    tfp = new VerilatedFstC();
    top = new Vtop();
    Verilated::mkdir("build/logs");
    contextp->commandArgs(argc, argv);

    // 初始化 waveform tracer
    top->trace(tfp, 20);
    contextp->traceEverOn(true);
    tfp->open("build/logs/wave.fst");

    // 初始化 NVBoard
    nvboard_bind_all_pins(top);
    nvboard_init();

    // 开始仿真
    sim_start();

#if VM_COVERAGE
    Verilated::mkdir("build/logs");
    contextp->coveragep()->write("build/logs/coverage.dat");
#endif

    // 结束仿真
    sim_exit();

    return 0;
}
