#include <memory/host.h>
#include <memory/paddr.h>
#include <device/device.h>
#include <common.h>
#include <utils.h>

// === 设备物理地址 ===
#define IO_SPACE_MAX (32 * 1024 * 1024)

extern RingBuf *device_rb;

static uint8_t *io_space = NULL;
static uint8_t *p_space = NULL;
uint8_t *new_space(int size) {
  uint8_t *p = p_space;
  size = (size + (PAGE_SIZE - 1)) & ~PAGE_MASK;
  p_space += size;
  assert(p_space - io_space < IO_SPACE_MAX);
  return p;
}

static void init_space() {
  io_space = (uint8_t *) malloc(IO_SPACE_MAX);
  assert(io_space);
  p_space = io_space;
}

// === 设备虚拟地址 ===
#define NR_DEVICES 5

// 设备列表
static IOMap devices[NR_DEVICES] = {};
static int nr_devices = 0;

static IOMap *fetch_mmio_device(paddr_t addr) {
  int mapid = find_mapid_by_addr(devices, nr_devices, addr);
  return (mapid == -1 ? NULL : &devices[mapid]);
}

static void report_mmio_overlap(const char *name1, paddr_t l1, paddr_t r1, const char *name2, paddr_t l2, paddr_t r2) {
  panic("MMIO region %s@[" FMT_PADDR ", " FMT_PADDR "] is overlapped with %s@[" FMT_PADDR ", " FMT_PADDR "]", name1, l1, r1, name2, l2, r2);
}

void add_device(const char *name, paddr_t addr, void *space, uint32_t len, io_callback_t callback) {
  assert(nr_devices < NR_DEVICES);
  paddr_t left = addr, right = addr + len - 1;
  if (in_pmem(left) || in_pmem(right)) {
    report_mmio_overlap(name, left, right, "pmem", PMEM_LEFT, PMEM_RIGHT);
  }
  for (int i = 0; i < nr_devices; i++) {
    if (left <= devices[i].high && right >= devices[i].low) {
      report_mmio_overlap(name, left, right, devices[i].name, devices[i].low, devices[i].high);
    }
  }

  devices[nr_devices] = (IOMap) {.name=name, .low =left, .high = right, .space = space, .callback = callback};
  Log("Add mmio map '%s' at [" FMT_PADDR ", " FMT_PADDR "]", devices[nr_devices].name, devices[nr_devices].low, devices[nr_devices].high);

  nr_devices++;
}

static void check_bound(IOMap *map, paddr_t addr) {
  if (map == NULL) {
    Assert(map != NULL, "address (" FMT_PADDR ") is out of bound", addr);
  } else {
#ifdef CONFIG_DTRACE
    if(!(addr <= map->high && addr >= map->low)) {
      print_rb(device_rb);
      delete_rb(device_rb);
    }
#endif
    Assert(addr <= map->high && addr >= map->low, "address (" FMT_PADDR ") is out of bound {%s} [" FMT_PADDR ", " FMT_PADDR "]",
        addr, map->name, map->low, map->high);
  }
}

static void invoke_callback(io_callback_t c, paddr_t offset, int len, bool is_write) {
  if (c != NULL) { c(offset, len, is_write); }
}

extern bool skip_diff;

uint32_t read_device(paddr_t addr, int len) {
  IOMap* device = fetch_mmio_device(addr);
  check_bound(device, addr);
  IFDEF(CONFIG_DTRACE, write_rb(device_rb, "read  device[%d]", addr));
  IFDEF(CONFIG_DIFFTEST, skip_diff = true);
  paddr_t offset = addr - device->low;
  invoke_callback(device->callback, offset, len, false); // prepare data to read
  word_t ret = host_read(device->space + offset, len);
  return ret;
}

void write_device(paddr_t addr, int len, word_t data) {
  IOMap* device = fetch_mmio_device(addr);
  check_bound(device, addr);
  IFDEF(CONFIG_DTRACE, write_rb(device_rb, "write device[%d] = %d", addr, data));
  IFDEF(CONFIG_DIFFTEST, skip_diff = true);
  paddr_t offset = addr - device->low;
  host_write(device->space + offset, len, data);
  invoke_callback(device->callback, offset, len, true);
}

void init_deivce() {
  init_space();
  IFDEF(CONFIG_HAS_SERIAL, init_serial());
  IFDEF(CONFIG_HAS_TIMER, init_timer());
}
void delete_device() {
  Log("Delete device");
  free(io_space);
}