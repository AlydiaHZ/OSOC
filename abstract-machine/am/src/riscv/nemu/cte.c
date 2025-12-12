#include <am.h>
#include <riscv/riscv.h>
#include <klib.h>

static Context *(*user_handler)(Event, Context *) = NULL;

Context *__am_irq_handle(Context *c) {
  if (user_handler) {
    Event ev = {0};
    switch (c->mcause) {
      case EXC_ENV_CALL_FROM_M: {
        if (c->GPR1 == -1) {
          ev.event = EVENT_YIELD;
        }
        break;
      }
      default:
        ev.event = EVENT_ERROR;
        break;
    }
    c = user_handler(ev, c);
    assert(c != NULL);
    switch (c->mcause) {
      case EXC_ENV_CALL_FROM_M: {
        c->mepc += 4; // 根据异常类型 +4
        break;
      }
    }
  }

  return c;
}

extern void __am_asm_trap(void);

bool cte_init(Context *(*handler)(Event, Context *)) {
  // initialize exception entry
  asm volatile("csrw mtvec, %0" : : "r"(__am_asm_trap));

  // register event handler
  user_handler = handler;

  return true;
}

Context *kcontext(Area kstack, void (*entry)(void *), void *arg) {
  uintptr_t context_addr = (uintptr_t)(kstack.end - sizeof(Context)) & ~(sizeof(uintptr_t) - 1);

  Context *c = (Context *) context_addr;

  c->mcause = EXC_ENV_CALL_FROM_M;
  c->mstatus = 0x1800;
  c->mepc = (uintptr_t) entry - 4;
  c->a0 = (uintptr_t) arg;

  return c;
}

void yield() {
#ifdef __riscv_e
  asm volatile("li a5, -1; ecall");
#else
  asm volatile("li a7, -1; ecall");
#endif
}

bool ienabled() {
  return false;
}

void iset(bool enable) {
}
