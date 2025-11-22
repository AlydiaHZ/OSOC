#include <cpu/cpu.h>
#include <monitor/monitor.h>

int main(int argc, char **argv) {
  init_monitor(argc, argv);

  cpu_start(argc, argv);

  return is_exit_status_bad();
}
