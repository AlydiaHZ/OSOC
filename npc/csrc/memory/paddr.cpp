#include <memory/paddr.h>
#include <memory/host.h>

static uint8_t pmem[CONFIG_MSIZE]
PG_ALIGN = {};

uint8_t *guest_to_host(uint32_t paddr) {
  return pmem + paddr - CONFIG_MBASE;
}

static uint32_t pmem_read(paddr_t addr, int len) {
  uint32_t ret = host_read(guest_to_host(addr), len);
  return ret;
}

static void pmem_write(paddr_t addr, int len, word_t data) {
  host_write(guest_to_host(addr), len, data);
}

static void out_of_bound(paddr_t addr) {
  printf("address = "
  FMT_PADDR
  " is out of bound of pmem ["
  FMT_PADDR
  ", "
  FMT_PADDR,
    addr, PMEM_LEFT, PMEM_RIGHT);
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

void init_mem() {
  memset(pmem, 0, CONFIG_MSIZE);
}

extern "C" {
word_t paddr_read_dpi(paddr_t addr, int len) { return paddr_read(addr, len); }
void paddr_write_dpi(paddr_t addr, int len, word_t data) { paddr_write(addr, len, data); }
}