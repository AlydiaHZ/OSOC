#include <common.h>
#include <cpu/cpu.h>
#include <memory/paddr.h>
#include <device/device.h>
#include <getopt.h>
#include <utils.h>
#include <sdb/sdb.h>
#include <difftest/difftest.h>

static char *log_file = NULL;
static char *img_file = NULL;
static char *elf_file = NULL;
static char *diff_file = NULL;

extern bool batch_mode;

// 环形缓冲区
IFDEF(CONFIG_MTRACE, RingBuf *memory_rb);
IFDEF(CONFIG_ITRACE, RingBuf *inst_rb);
IFDEF(CONFIG_DTRACE, RingBuf *device_rb);

void parse_argv(int argc, char *argv[]) {
  struct option long_options[] = {
    {"batch", no_argument,       NULL, 'b'},
    {"img",   required_argument, NULL, 'i'},
    {"log",   required_argument, NULL, 'l'},
    {"elf",   required_argument, NULL, 'e'},
    {"diff",  required_argument, NULL, 'd'},
    {0,       0,                 0,    0}
  };

  int opt;
  int option_index = 0;

  while ((opt = getopt_long(argc, argv, "bi:e:l:d:", long_options, &option_index)) != -1) {
    switch (opt) {
      case 'b':
        batch_mode = true;
        break;
      case 'i':
        img_file = optarg;
        break;
      case 'e':
        elf_file = optarg;
        break;
      case 'l':
        log_file = optarg;
        break;
      case 'd':
        diff_file = optarg;
        break;
      default:
        break;
    }
  }
}

void init_disasm();

long img_size;

int main(int argc, char **argv) {
  // 解析参数
  parse_argv(argc, argv);

  // 初始化日志
  init_log(log_file);

  // 导入内存
  img_size = init_mem(img_file);

  // 指令追踪
  IFDEF(CONFIG_ITRACE, inst_rb = init_rb(CONFIG_ITRACE_RINGBUF_LINES, "instruction"));

  // 内存追踪
  IFDEF(CONFIG_MTRACE, memory_rb = init_rb(CONFIG_MTRACE_RINGBUF_LINES, "memory"));

  // 设备追踪
  IFDEF(CONFIG_DTRACE, device_rb = init_rb(CONFIG_DTRACE_RINGBUF_LINES, "device"));

  // 函数追踪
  IFDEF(CONFIG_FTRACE, init_readelf(elf_file));
  IFDEF(CONFIG_FTRACE, init_func_stack(CONFIG_FTRACE_LINES));

  // 初始化设备
  IFDEF(CONFIG_DEVICE, init_deivce());

  // 初始化 sdb
  init_sdb();

  // 初始化 capstone
  IFDEF(CONFIG_ITRACE, init_disasm());

  // 初始化处理器
  init_cpu(argc, argv);

  // difftest
  IFDEF(CONFIG_DIFFTEST, init_difftest(diff_file));

  // sdb 循环
  sdb_loop();

  sim_exit();
  IFDEF(CONFIG_ITRACE, delete_rb(inst_rb));
  IFDEF(CONFIG_MTRACE, delete_rb(memory_rb));
  IFDEF(CONFIG_DTRACE, delete_rb(device_rb));
  IFDEF(CONFIG_FTRACE, delete_func_stack());
  IFDEF(CONFIG_DEVICE, delete_device());

  return is_exit_status_bad();
}
