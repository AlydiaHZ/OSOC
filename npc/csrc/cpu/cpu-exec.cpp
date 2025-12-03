#include "Vtop.h"
#include "verilated.h"
#include "common.h"
#include "utils.h"
#include "register/register.h"
#include <sdb/sdb.h>
#include <cpu/cpu.h>
#include <locale.h>

#define CPU(n) concat(top->io_, n)

static VerilatedContext *contextp = NULL;
static Vtop *top = NULL;

#ifdef CONFIG_TRACE_WAVE
#include "verilated_fst_c.h"
static VerilatedFstC *tfp = NULL;
static word_t timeCount = 0;
#endif

#ifdef CONFIG_NVBOARD
#include <nvboard.h>
void nvboard_bind_all_pins(Vtop * top);
#endif

// npc 内部寄存器组 PC
VlUnpacked<IData, 32> gpr;
uint32_t pc = 0x80000000;

// 执行步长
uint64_t g_nr_guest_inst = 0;
static uint64_t g_timer = 0; // unit: us

static void trace_and_difftest() {
#ifdef CONFIG_WATCHPOINT
  if (npc_state.state != NPC_END && comp_wp()) npc_state.state = NPC_STOP;
#endif
}

void exec_once() {
  top->clock = 0;
  top->eval();
  top->clock = 1;
  top->eval();
  IFDEF(CONFIG_TRACE_WAVE, tfp->dump(timeCount++));
}

void sim_reset() {
  top->reset = 1;
  exec_once();
  top->reset = 0;
}

static void execute(uint64_t n) {
  for (; n > 0; n--) {
    exec_once();
    gpr = top->rootp->top__DOT__gpr__DOT__regFile_ext__DOT__Memory;
    pc = CPU(pc);
    g_nr_guest_inst++;
    trace_and_difftest();
    if (npc_state.state != NPC_RUNNING) break;
  }
}

static void statistic() {
  setlocale(LC_NUMERIC, "");
#define NUMBERIC_FMT MUXDEF(CONFIG_TARGET_AM, "%", "%'") PRIu64
  Log("host time spent = " NUMBERIC_FMT " us", g_timer);
  Log("total guest instructions = " NUMBERIC_FMT, g_nr_guest_inst);
  if (g_timer > 0) Log("simulation frequency = " NUMBERIC_FMT " inst/s", g_nr_guest_inst * 1000000 / g_timer);
  else
    Log("Finish running in less than 1 us and can not calculate the simulation frequency");
  reg_display();
}

void sim_start(uint64_t n) {
  switch (npc_state.state) {
    case NPC_END:
    case NPC_ABORT:
    case NPC_QUIT:
      Error("Program execution has ended. To restart the program, exit NPC and run again.\n");
      return;
    default:
      npc_state.state = NPC_RUNNING;
  }
  uint64_t timer_start = get_time();

  execute(n);

  uint64_t timer_end = get_time();
  g_timer += timer_end - timer_start;

  switch (npc_state.state) {
    case NPC_RUNNING:
      npc_state.state = NPC_STOP;
      break;
    case NPC_END:
    case NPC_ABORT:
      Log("nemu: %s at pc = " FMT_WORD,
          (npc_state.state == NPC_ABORT ? ANSI_FMT("ABORT", ANSI_FG_RED) :
           (npc_state.halt_ret == 0 ? ANSI_FMT("HIT GOOD TRAP", ANSI_FG_GREEN) :
            ANSI_FMT("HIT BAD TRAP", ANSI_FG_RED))),
          top->io_pc);
    case NPC_QUIT:
      statistic();
  }
}

void sim_exit() {
  top->final();
  IFDEF(CONFIG_TRACE_WAVE, tfp->close());
}

void init_cpu(int argc, char **argv) {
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

  sim_reset();
}

void assert_fail_msg() {
  reg_display();
}