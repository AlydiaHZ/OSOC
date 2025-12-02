#include "common.h"
#include <memory/paddr.h>
#include <device/device.h>
#include <getopt.h>
#include <utils.h>

static char *log_file = NULL;
static char *img_file = NULL;

void init_mem() {
  const uint32_t img[] = {
    0x01400513,  // addi	a0,zero,20
    0x010000e7,  // jalr	ra,16(zero) # 10 <fun>
    0x00c000e7,  // jalr	ra,12(zero) # c <halt>
    0x00100073,  // ebreak (used as nemu_trap)
    0x00a50513,  // addi	a0,a0,10
    0x00008067   // jalr	zero,0(ra)
  };
  Log("physical memory area [" FMT_PADDR ", " FMT_PADDR "]", PMEM_LEFT, PMEM_RIGHT);
  memset(guest_to_host(RESET_VECTOR), 0, CONFIG_MSIZE);
  memcpy(guest_to_host(RESET_VECTOR), img, sizeof(img));
}

static long load_img() {
  if (img_file == NULL) {
    Log("No image is given. Use the default build-in image.");
    return 4096; // built-in image size
  }

  FILE *fp = fopen(img_file, "rb");
  Assert(fp, "Can not open '%s'", img_file);

  fseek(fp, 0, SEEK_END);
  long size = ftell(fp);

  Log("The image is %s, size = %ld", img_file, size);

  fseek(fp, 0, SEEK_SET);
  int ret = fread(guest_to_host(RESET_VECTOR), size, 1, fp);
  assert(ret == 1);

  fclose(fp);
  return size;
}

void parse_argv(int argc, char *argv[]) {
  struct option long_options[] = {
    {"img", required_argument, NULL, 'i'},
    {"log", required_argument, NULL, 'l'},
    {0,     0,                 0,    0}
  };

  int opt;
  int option_index = 0;

  while ((opt = getopt_long(argc, argv, "i:l:", long_options, &option_index)) != -1) {
    switch (opt) {
      case 'i':
        img_file = optarg;
        break;
      case 'l':
        log_file = optarg;
        break;
      default:
        break;
    }
  }
}

void init_monitor(int argc, char *argv[]) {
  // 解析参数
  parse_argv(argc, argv);

  // 日志
  init_log(log_file);

  // 默认内存
  init_mem();

  // 导入内存
  load_img();

  // 初始化设备
  IFDEF(CONFIG_DEVICE, init_deivce());
}