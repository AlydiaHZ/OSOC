#include <common.h>
#include <cpu/cpu.h>
#include <memory/paddr.h>
#include <device/device.h>
#include <getopt.h>
#include <utils.h>
#include <sdb/sdb.h>

static char *log_file = NULL;
static char *img_file = NULL;

extern bool batch_mode;

void parse_argv(int argc, char *argv[]) {
  struct option long_options[] = {
    {"batch", no_argument,       NULL, 'b'},
    {"img",   required_argument, NULL, 'i'},
    {"log",   required_argument, NULL, 'l'},
    {0,       0,                 0,    0}
  };

  int opt;
  int option_index = 0;

  while ((opt = getopt_long(argc, argv, "bi:l:", long_options, &option_index)) != -1) {
    switch (opt) {
      case 'b':
        batch_mode = true;
        break;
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
  init_log(log_file);

  // 导入内存
  init_img(img_file);

  // 初始化设备
  IFDEF(CONFIG_DEVICE, init_deivce());

  // 初始化 sdb
  init_sdb();

  // 初始化处理器
  init_cpu(argc, argv);

  // sdb 循环
  sdb_loop();

  return is_exit_status_bad();
}
