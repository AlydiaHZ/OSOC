#include <memory/paddr.h>
#include <memory/host.h>

static uint8_t pmem[CONFIG_MSIZE]
PG_ALIGN = {};

uint8_t *guest_to_host(uint32_t paddr) {
  return pmem + paddr - CONFIG_MBASE;
}

static uint32_t pmem_read(paddr_t addr, int len) {
  uint32_t ret = host_read(guest_to_host(addr), len);
//  printf("memory[0x%08x] = 0x%08x\n", addr, ret);
  return ret;
}

static void pmem_write(paddr_t addr, int len, word_t data) {
  host_write(guest_to_host(addr), len, data);
//  printf("memory[0x%08x] = 0x%08x\n", addr, data);
}

static void out_of_bound(paddr_t addr) {
  printf(ANSI_FG_RED
  "address = "
  FMT_PADDR
  " is out of bound of pmem ["
  FMT_PADDR
  ", "
  FMT_PADDR
  "]"
  ANSI_NONE
  "\n", addr, PMEM_LEFT, PMEM_RIGHT);
//  assert(0);
}

uint32_t paddr_read(paddr_t addr, int len) {
  if (likely(in_pmem(addr))) return pmem_read(addr, len);
  out_of_bound(addr);
  return 0;
}

void paddr_write(paddr_t addr, int len, word_t data) {
  if (likely(in_pmem(addr))) {
    pmem_write(addr, len, data);
    return;
  }
  out_of_bound(addr);
}

//static const uint32_t img[] = {
//  0x00000297,  // auipc t0,0
//  0x00028823,  // sb  zero,16(t0)
//  0x0102c503,  // lbu a0,16(t0)
//  0x00100073,  // ebreak (used as nemu_trap)
//  0xdeadbeef,  // some data
//};

static const uint32_t img[] = {
  0x01400513,  // addi	a0,zero,20
  0x010000e7,  // jalr	ra,16(zero) # 10 <fun>
  0x00c000e7,  // jalr	ra,12(zero) # c <halt>
  0x00c00067,  // jalr	zero,12(zero) # c <halt>
  0x00a50513,  // addi	a0,a0,10
  0x00008067   // jalr	zero,0(ra)
};

void init_mem() {
  puts(ANSI_FG_BLUE
  "=====    INIT MEMORY   ====="
  ANSI_NONE);
  memset(pmem, 0, CONFIG_MSIZE);
  memcpy(guest_to_host(RESET_VECTOR), img, sizeof(img));
}

// DPI-C
extern "C" {
word_t paddr_fetch_dpi(paddr_t addr, int len) {
//  printf("fetch ");
  return paddr_read(addr, len);
}
word_t paddr_read_dpi(paddr_t addr, int len) {
//  printf("read  ");
  return paddr_read(addr, len);
}
void paddr_write_dpi(paddr_t addr, int len, word_t data) {
//  printf("write ");
  paddr_write(addr, len, data);
}
}