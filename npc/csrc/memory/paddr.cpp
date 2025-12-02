#include <memory/paddr.h>
#include <memory/host.h>
#include <device/device.h>

static uint8_t pmem[CONFIG_MSIZE]
PG_ALIGN = {};

uint8_t *guest_to_host(uint32_t paddr) {
  return pmem + paddr - CONFIG_MBASE;
}

static uint32_t pmem_read(paddr_t addr, int len) {
  uint32_t ret = host_read(guest_to_host(addr), len);
//  printf("memory[0x%08x] = 0x%08x", addr, ret);
  return ret;
}

static void pmem_write(paddr_t addr, int len, word_t data) {
  host_write(guest_to_host(addr), len, data);
//  printf("memory[0x%08x] = 0x%08x", addr, data);
}

static void out_of_bound(paddr_t addr) {
  printf(ANSI_FG_RED "address = " FMT_PADDR " is out of bound of pmem [" FMT_PADDR ", " FMT_PADDR "]" ANSI_NONE "\n", addr, PMEM_LEFT, PMEM_RIGHT);
  assert(0);
}

uint32_t paddr_fetch(paddr_t addr, int len) {
  if (likely(in_pmem(addr))) return pmem_read(addr, len);
  printf("fetch ");
  out_of_bound(addr);
  return 0;
}

uint32_t paddr_read(paddr_t addr, int len) {
  if (likely(in_pmem(addr))) return pmem_read(addr, len);
  IFDEF(CONFIG_DEVICE, return read_device(addr, len));
  printf("read  ");
  out_of_bound(addr);
  return 0;
}

void paddr_write(paddr_t addr, int len, word_t data) {
  if (likely(in_pmem(addr))) {return pmem_write(addr, len, data);}
  IFDEF(CONFIG_DEVICE, return write_device(addr, len, data));
  printf("write ");
  out_of_bound(addr);
}

// DPI-C
extern "C" {
word_t paddr_fetch_dpi(paddr_t addr, int len) {
  return paddr_fetch(addr, len);
}
word_t paddr_read_dpi(paddr_t addr, int len) {
  return paddr_read(addr, len);
}
void paddr_write_dpi(paddr_t addr, int len, word_t data) {
  paddr_write(addr, len, data);
}
}