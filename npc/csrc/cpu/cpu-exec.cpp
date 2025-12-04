#include "Vtop.h"
#include "verilated.h"
#include "common.h"
#include "register/register.h"
#include <sdb/sdb.h>
#include <utils.h>
#include <cpu/cpu.h>
#include <locale.h>

#define SINGLE_PRINT_MAX 10
static bool single_print = false;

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

VlUnpacked<IData, 32> gpr; // npc 内部寄存器组
uint32_t pc = 0x80000000; // npc 内部 PC
uint64_t g_nr_guest_inst = 0; // 执行步长
static uint64_t g_timer = 0; // unit: us
static char logbuf[128]; // 日志

static void trace_and_difftest() {
#ifdef CONFIG_ITRACE
  log_write("%s\n", logbuf);
  if (single_print) puts(logbuf);
#endif
#ifdef CONFIG_WATCHPOINT
  if (npc_state.state != NPC_END && comp_wp()) npc_state.state = NPC_STOP;
#endif
}

IFDEF(CONFIG_ITRACE,
extern RingBuf *inst_rb
);

void exec_once() {
  uint32_t pc = top->io_pc;
  uint32_t inst = top->io_inst;

  top->clock = 0;
  top->eval();
  top->clock = 1;
  top->eval();

  IFDEF(CONFIG_TRACE_WAVE, tfp->dump(timeCount++));
  uint32_t new_pc = top->io_pc;

#ifdef CONFIG_ITRACE
  char *p = logbuf;
  p += snprintf(p, sizeof (logbuf), FMT_WORD ": ", pc);
  for (int i = 3; i >= 0; i--) {
    p += snprintf(p, 4, "%02x ", *((uint8_t *)&inst + i));
  }
  void disassemble(char *str, int size, uint32_t pc, uint8_t *code, int nbyte);
  disassemble(p, logbuf + sizeof(logbuf) - p, pc, (uint8_t *)&inst, 4);
  write_rb(inst_rb, logbuf);
#endif

#ifdef CONFIG_FTRACE
  if((top->io_inst & 0x7F) == 0x6F || (top->io_inst & 0x7F) == 0x67) {
    if(top->io_inst == 0x00008067)
      pop_func_stack(pc, new_pc);
    else
      push_func_stack(pc, new_pc);
  }
#endif
}

void sim_reset() {
  top->reset = 1;
  top->clock = 0;
  top->eval();
  top->clock = 1;
  top->eval();
  top->reset = 0;
}

static void execute(uint64_t n) {
  if (n < SINGLE_PRINT_MAX) single_print = true;
  for (; n > 0; n--) {
    exec_once();
    gpr = top->rootp->top__DOT__gpr__DOT__regFile_ext__DOT__Memory;
    pc = top->io_pc;
    g_nr_guest_inst++;
    trace_and_difftest();
    IFDEF(CONFIG_ITRACE, memset(logbuf, '\0', sizeof(logbuf)));
    if (npc_state.state != NPC_RUNNING) break;
  }
}

static void statistic() {
  setlocale(LC_NUMERIC, "");
#define NUMBERIC_FMT MUXDEF(CONFIG_TARGET_AM, "%", "%'") PRIu64
  Log("host time spent = "
  NUMBERIC_FMT
  " us", g_timer);
  Log("total guest instructions = "
  NUMBERIC_FMT, g_nr_guest_inst);
  if (g_timer > 0)
    Log("simulation frequency = "
  NUMBERIC_FMT
  " inst/s", g_nr_guest_inst * 1000000 / g_timer);
  else
  Log("Finish running in less than 1 us and can not calculate the simulation frequency");
  reg_display();
}

void sim_start(uint64_t n) {
  switch (npc_state.state) {
    case NPC_END:
    case NPC_ABORT:
    case NPC_QUIT:
      Error("Program execution has ended. To restart the program, exit NPC and run again.");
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
      Log("nemu: %s at pc = "
      FMT_WORD, (npc_state.state == NPC_ABORT ? ANSI_FMT("ABORT", ANSI_FG_RED) : (npc_state.halt_ret == 0 ? ANSI_FMT(
        "HIT GOOD TRAP", ANSI_FG_GREEN) : ANSI_FMT("HIT BAD TRAP", ANSI_FG_RED))), top->io_pc);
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
  IFDEF(CONFIG_ITRACE, print_rb(inst_rb));
  statistic();
}