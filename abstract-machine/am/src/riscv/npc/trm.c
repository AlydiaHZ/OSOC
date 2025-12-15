#include <am.h>
#include <npc.h>
#include <klib.h>

extern char _heap_start;

int main(const char *args);

extern char _pmem_start;
#define PMEM_SIZE (128 * 1024 * 1024)
#define PMEM_END  ((uintptr_t)&_pmem_start + PMEM_SIZE)

Area heap = RANGE(&_heap_start, PMEM_END);
static const char mainargs[MAINARGS_MAX_LEN] = TOSTRING(MAINARGS_PLACEHOLDER); // defined in CFLAGS

void putch(char ch) {
  outb(SERIAL_PORT, ch);
}

void halt(int code) {
  npc_trap(code);

  while (1);
}

void _trm_init() {
  uint32_t mvendorid, marchid;

  asm volatile("csrr %0, mvendorid" : "=r"(mvendorid)::);
  asm volatile("csrr %0, marchid" : "=r"(marchid)::);

  printf("Hello %c%c%c%c_%d\n",
         (mvendorid >> 24) & 0xff,
         (mvendorid >> 16) & 0xff,
         (mvendorid >> 8) & 0xff,
         (mvendorid >> 0) & 0xff,
         marchid);
  int ret = main(mainargs);
  halt(ret);
}
