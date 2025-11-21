#include "common.h"
#include <memory/paddr.h>

static long load_img(const char *img_file) {
  if (img_file == NULL) {
    puts("No image is given. Use the default build-in image.");
    return 4096; // built-in image size
  }

  FILE *fp = fopen(img_file, "rb");
  if (fp == NULL)
    printf("Can not open '%s'", img_file);

  fseek(fp, 0, SEEK_END);
  long size = ftell(fp);

  printf("The image is %s, size = %ld\n", img_file, size);

  fseek(fp, 0, SEEK_SET);
  int ret = fread(guest_to_host(RESET_VECTOR), size, 1, fp);
  assert(ret == 1);

  fclose(fp);
  return size;
}

static const uint32_t img[] = {
  0x01400513,  // addi	a0,zero,20
  0x010000e7,  // jalr	ra,16(zero) # 10 <fun>
  0x00c000e7,  // jalr	ra,12(zero) # c <halt>
  0x00100073,  // ebreak (used as nemu_trap)
  0x00a50513,  // addi	a0,a0,10
  0x00008067   // jalr	zero,0(ra)
};

void init_mem() {
  puts(ANSI_FG_BLUE "=====    INIT MEMORY   =====" ANSI_NONE);
  memset(guest_to_host(RESET_VECTOR), 0, CONFIG_MSIZE);
  load_img("/home/parallels/ysyx-workbench/npc/resource/mem.bin");
//  memcpy(guest_to_host(RESET_VECTOR), img, sizeof(img));
}