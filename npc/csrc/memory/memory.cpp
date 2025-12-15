#include <memory/paddr.h>
#include <memory/host.h>
#include <device/device.h>
#include <utils.h>

IFDEF(CONFIG_MTRACE, extern RingBuf* memory_rb);

uint8_t pmem[CONFIG_MSIZE] PG_ALIGN = {};

uint8_t *guest_to_host(uint32_t paddr) {return pmem + paddr - CONFIG_MBASE;}

static uint32_t pmem_read(paddr_t addr, int len) {
  uint32_t ret = host_read(guest_to_host(addr), len);
  return ret;
}

static void pmem_write(paddr_t addr, int len, word_t data) {host_write(guest_to_host(addr), len, data);}

extern RingBuf *inst_rb;

static void out_of_bound(paddr_t addr) {
  printf(ANSI_FG_RED "address = " FMT_PADDR " is out of bound of pmem [" FMT_PADDR ", " FMT_PADDR "]" ANSI_NONE "\n", addr, PMEM_LEFT, PMEM_RIGHT);
  IFDEF(CONFIG_ITRACE, print_rb(inst_rb));
  IFDEF(CONFIG_FTRACE, print_func_stack());
  assert(0);
}

uint32_t paddr_fetch(paddr_t addr, int len) {
  if (likely(in_pmem(addr))) return pmem_read(addr, len);
  out_of_bound(addr);
  return 0;
}

uint32_t paddr_read(paddr_t addr, int len) {
  IFDEF(CONFIG_MTRACE, write_rb(memory_rb, "read  memory[%d]", addr));
  if (likely(in_pmem(addr))) return pmem_read(addr, len);
  IFDEF(CONFIG_DEVICE, return read_device(addr, len));
  printf("read  ");
  out_of_bound(addr);
  return 0;
}

void paddr_write(paddr_t addr, int len, word_t data) {
  IFDEF(CONFIG_MTRACE, write_rb(memory_rb, "write memory[%d] = %d", addr, data));
  if (likely(in_pmem(addr))) {return pmem_write(addr, len, data);}
  IFDEF(CONFIG_DEVICE, return write_device(addr, len, data));
  printf("write ");
  out_of_bound(addr);
}

long init_mem(const char *img_file) {
  FILE *fp = fopen(img_file, "rb");
  Assert(fp, "Can not open '%s'", img_file);

  fseek(fp, 0, SEEK_END);
  long size = ftell(fp);

  Log("Using image: %s, size = %ld", img_file, size);

  fseek(fp, 0, SEEK_SET);
  int ret = fread(guest_to_host(RESET_VECTOR), size, 1, fp);
  assert(ret == 1);

  fclose(fp);

  return size;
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