#include <common.h>
#include <utils.h>

FILE *log_fp;
extern uint64_t g_nr_guest_inst;

bool need_log() {
  return MUXDEF(CONFIG_TRACE, g_nr_guest_inst >= CONFIG_TRACE_START && g_nr_guest_inst <= CONFIG_TRACE_END, false);
}

void init_log(const char *log_file) {
  log_fp = fopen(log_file, "w");
  Assert(log_fp, "Can not open %s", log_file);
  Log("Using log file: %s", log_file);
}
