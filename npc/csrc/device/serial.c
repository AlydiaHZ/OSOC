#include <device/device.h>
#include <common.h>

static uint8_t *serial_base = NULL;

static void serial_callback(uint32_t offset, int len, bool is_write) {
  if (offset == 0 && is_write) putc(serial_base[0], stderr);
}

void init_serial() {
  serial_base = new_space(4);
  add_device("serial", CONFIG_SERIAL_MMIO, serial_base, 4, serial_callback);
}