#include "Vtop.h"
#include "verilated_fst_c.h"
#include <common.h>
#include "memory/paddr.h"
#ifdef CONFIG_NVBOARD
#include <nvboard.h>
#endif

static VerilatedContext *contextp = NULL;
static Vtop *top = NULL;

#ifdef CONFIG_TRACE_WAVE
static VerilatedFstC *tfp = NULL;
#endif

#ifdef CONFIG_NVBOARD
void nvboard_bind_all_pins(Vtop * top);
#endif

void single_cycle() {
  top->clock = 0;
  top->eval();
  top->clock = 1;
  top->eval();
}

void sim_reset(int n) {
  top->reset = 1;
  while (n-- > 0) single_cycle();
  top->reset = 0;
}

void sim_start() {
//  sim_reset(10);
  while (1) {
#ifdef CONFIG_NVBOARD
    nvboard_update();
#endif
    printf("%x\n", paddr_read(0x80000000, 4));
    single_cycle();
    printf("%x\n", paddr_read(0x80000000, 4));
    break;
  }
}

void sim_exit() {
  top->final();

#ifdef CONFIG_TRACE_WAVE
  tfp->close();
#endif
}

int main(int argc, char **argv) {
  // 初始化 verilator
  contextp = new VerilatedContext();
  contextp->commandArgs(argc, argv); // 初始化随机数
  top = new Vtop();
  Verilated::mkdir("build/logs");

#ifdef CONFIG_TRACE_WAVE
  // 初始化 waveform tracer
  tfp = new VerilatedFstC();
  top->trace(tfp, 20);
  contextp->traceEverOn(true);
  tfp->open("build/logs/wave.fst");
#endif

#ifdef CONFIG_NVBOARD
  // 初始化 NVBoard
  nvboard_bind_all_pins(top);
  nvboard_init();
#endif

  // 初始化内存
  init_mem();

  puts(ANSI_FG_BLUE "===== SIMULATION START =====" ANSI_NONE);
  sim_start();

  // 结束仿真
  sim_exit();

  return 0;
}
