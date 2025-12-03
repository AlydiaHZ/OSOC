#include <common.h>
#include <cpu/cpu.h>
#include <memory/paddr.h>
#include <device/device.h>
#include <getopt.h>
#include <utils.h>

static char *log_file = NULL;
static char *img_file = NULL;
FILE *log_fp;

static void init_img() {
  FILE *fp = fopen(img_file, "rb");
  Assert(fp, "Can not open '%s'", img_file);

  fseek(fp, 0, SEEK_END);
  long size = ftell(fp);

  Log("Using image: %s, size = %ld", img_file, size);

  fseek(fp, 0, SEEK_SET);
  int ret = fread(guest_to_host(RESET_VECTOR), size, 1, fp);
  assert(ret == 1);

  fclose(fp);
}

static void init_log() {
  log_fp = fopen(log_file, "w");
  Assert(log_fp, "Can not open %s", log_file);
  Log("Using log file: %s", log_file);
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

int main(int argc, char **argv) {
  // 解析参数
  parse_argv(argc, argv);

  // 初始化日志
  init_log();

  // 导入内存
  init_log();

  // 初始化设备
  IFDEF(CONFIG_DEVICE, init_deivce());

//  cpu_start(argc, argv);

  return 0;
}
