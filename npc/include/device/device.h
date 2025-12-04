#ifndef NPC_DEVICE_H
#define NPC_DEVICE_H

#include <common.h>

typedef void(*io_callback_t)(uint32_t, int, bool);

uint8_t *new_space(int size);

typedef struct {
  const char *name;
  paddr_t low;
  paddr_t high;
  void *space;
  io_callback_t callback;
} IOMap;

static inline bool map_inside(IOMap *map, paddr_t addr) {
  return (addr >= map->low && addr <= map->high);
}

static inline int find_mapid_by_addr(IOMap *maps, int size, paddr_t addr) {
  int i;
  for (i = 0; i < size; i++) {
    if (map_inside(maps + i, addr)) {
      return i;
    }
  }
  return -1;
}

void add_device(const char *name, paddr_t addr, void *space, uint32_t len, io_callback_t callback);

uint32_t read_device(paddr_t addr, int len);

void write_device(paddr_t addr, int len, word_t data);

void init_serial();
void init_timer();
void init_deivce();
void delete_device();

#endif //NPC_DEVICE_H
