#include "Vtop.h"
#include "verilated_fst_c.h"
#include "main.h"

#ifdef CONFIG_NVBOARD
#include <nvboard.h>
#endif

#define CPU(n) concat(top->io_, n)

static VerilatedContext *contextp = NULL;
static Vtop *top = NULL;

#ifdef CONFIG_TRACE_WAVE
static VerilatedFstC *tfp = NULL;
static word_t timeCount = 0;
#endif

#ifdef CONFIG_NVBOARD
void nvboard_bind_all_pins(Vtop * top);
#endif

// npc 内部寄存器组
VlUnpacked<IData, 32> gpr;

void exec_once() {
  top->clock = 0;
  top->eval();
  top->clock = 1;
  top->eval();
  IFDEF(CONFIG_TRACE_WAVE, tfp->dump(timeCount++));
}

void sim_reset() {
  puts(ANSI_FG_BLUE "===== SIMULATION RESET =====" ANSI_NONE);
  top->reset = 1;
  exec_once();
  top->reset = 0;
}

void sim_exec(uint64_t n) {
  for (; n > 0; n--) {
    exec_once();
    gpr = top->rootp->top__DOT__gpr__DOT__regFile_ext__DOT__Memory;
    if (npc_state.state != NPC_RUNNING) break;
  }
}

void sim_start() {
  puts(ANSI_FG_BLUE "===== SIMULATION START =====" ANSI_NONE);
  npc_state.state = NPC_RUNNING;
//  puts("PC\t\tinst\t\toperation");
  sim_exec(-1);
  puts(ANSI_FG_BLUE "===== SIMULATION END   =====" ANSI_NONE);
  reg_display();
}

void sim_exit() {
  top->final();
  IFDEF(CONFIG_TRACE_WAVE, tfp->close());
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

  sim_reset();

  sim_start();

  sim_exit();

  return 0;
}
