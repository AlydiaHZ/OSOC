#include <device/device.h>
#include <common.h>
#include <utils.h>

static uint32_t *timer_base = NULL;

static void timer_callback(uint32_t offset, int len, bool is_write) {
  assert(offset == 0 || offset == 4);
  if (!is_write && offset == 0) {
    uint64_t us = get_time();
    timer_base[0] = (uint32_t)us;
    timer_base[1] = us >> 32;
  }
}

void init_timer() {
  timer_base = (uint32_t *) new_space(8);
  add_device("timer", CONFIG_TIMER_MMIO, timer_base, 8, timer_callback);
}