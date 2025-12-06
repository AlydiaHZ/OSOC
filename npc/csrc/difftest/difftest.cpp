#include <dlfcn.h>
#include <common.h>
#include <utils.h>
#include <difftest/difftest.h>
#include <memory/paddr.h>
#include <register/register.h>
#include <cpu/cpu.h>

void (*ref_difftest_memcpy)(paddr_t addr, void *buf, size_t n, bool direction) = NULL;

void (*ref_difftest_regcpy)(void *dut, bool direction) = NULL;

void (*ref_difftest_exec)(uint64_t n) = NULL;

void (*ref_difftest_raise_intr)(uint64_t NO) = NULL;

void (*ref_difftest_pccpy)(paddr_t *dut, bool direction) = NULL;

extern long img_size;
void init_difftest(char *ref_so_file) {
  assert(ref_so_file != NULL);

  void *handle;
  handle = dlopen(ref_so_file, RTLD_LAZY);
  Assert(handle, "Can not open %s", ref_so_file);

  // 初始化 nemu
  using difftest_init_t = void (*)(int);
  void (*ref_difftest_init)(int) = reinterpret_cast<difftest_init_t>(dlsym(handle, "difftest_init"));
  assert(ref_difftest_init);

  using difftest_memcpy_t = void (*)(paddr_t addr, void *buf, size_t n, bool direction);
  ref_difftest_memcpy = reinterpret_cast<difftest_memcpy_t>(dlsym(handle, "difftest_memcpy"));
  assert(ref_difftest_memcpy);

  using difftest_regcpy_t = void (*)(void *dut, bool direction);
  ref_difftest_regcpy = reinterpret_cast<difftest_regcpy_t>(dlsym(handle, "difftest_regcpy"));
  assert(ref_difftest_regcpy);

  using difftest_exec_t = void (*)(uint64_t n);
  ref_difftest_exec = reinterpret_cast<difftest_exec_t>(dlsym(handle, "difftest_exec"));
  assert(ref_difftest_exec);

  using difftest_raise_intr_t = void (*)(uint64_t NO);
  ref_difftest_raise_intr = reinterpret_cast<difftest_raise_intr_t>(dlsym(handle, "difftest_raise_intr"));
  assert(ref_difftest_raise_intr);

  using difftest_pccpy_t = void (*)(paddr_t *dut, bool direction);
  ref_difftest_pccpy = reinterpret_cast<difftest_pccpy_t>(dlsym(handle, "difftest_pccpy"));
  assert(ref_difftest_pccpy);

  Log("Differential testing: %s", ANSI_FMT("ON", ANSI_FG_GREEN));

  ref_difftest_init(0);
  ref_difftest_pccpy(&pc, DIFFTEST_TO_REF);
  ref_difftest_memcpy(RESET_VECTOR, guest_to_host(RESET_VECTOR), img_size, DIFFTEST_TO_REF);
  ref_difftest_regcpy(&gpr[0], DIFFTEST_TO_REF);
}

extern const char *regs[];
extern uint8_t pmem[CONFIG_MSIZE] PG_ALIGN;

bool skip_diff = false;

void difftest_step(paddr_t pc, paddr_t new_pc) {
  if (skip_diff) {
    ref_difftest_pccpy(&new_pc, DIFFTEST_TO_REF);
    ref_difftest_regcpy(&gpr[0], DIFFTEST_TO_REF);
    skip_diff = false;
    return;
  }

  // diff pc
  uint32_t ref_pc;
  ref_difftest_pccpy(&ref_pc, DIFFTEST_TO_DUT);
  if (ref_pc != pc) {
    npc_state.state = NPC_ABORT;
    Error("pc is different before executing instruction, right = " FMT_WORD ", wrong = " FMT_WORD, ref_pc, pc);
    reg_display();
    return;
  }

  ref_difftest_exec(1);

  // diff 寄存器
  uint32_t ref_gpr[32];
  ref_difftest_regcpy(ref_gpr, DIFFTEST_TO_DUT);
  for (int i = 0; i < 32; i++) {
    if (ref_gpr[i] != gpr[i]) {
      npc_state.state = NPC_ABORT;
      Error("%s is different after executing instruction at pc = " FMT_WORD ", right = " FMT_WORD ", wrong = " FMT_WORD, regs[i], pc, ref_gpr[i], gpr[i]);
      reg_display();
      return;
    }
  }
}
