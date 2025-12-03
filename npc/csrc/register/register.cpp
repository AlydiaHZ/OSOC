#include "cpu/cpu.h"
#include "common.h"
#include <utils.h>

const char *regs[] = {
  "$0", "ra", "sp", "gp", "tp", "t0", "t1", "t2",
  "s0", "s1", "a0", "a1", "a2", "a3", "a4", "a5"
};

//const char *regs[] = {
//  "$0", "ra", "sp", "gp", "tp", "t0", "t1", "t2",
//  "s0", "s1", "a0", "a1", "a2", "a3", "a4", "a5",
//  "a6", "a7", "s2", "s3", "s4", "s5", "s6", "s7",
//  "s8", "s9", "s10", "s11", "t3", "t4", "t5", "t6"
//};

void reg_display() {
  int col = 4, raw = 4;
  for (int i = 0; i < col; i++) {
    const char *color = (i % 2 == 0) ? ANSI_BG_BLUE ANSI_FG_WHITE : ANSI_BG_CYAN ANSI_FG_BLACK;
    printf("%s", color);

    for (int j = 0; j < raw; j++) {
      int idx = j * col + i;
      printf("%s%-3s%s  0x%08x", ANSI_FG_YELLOW, regs[idx], color, gpr[idx]);
      if (j < 3) printf(" | ");
    }
    printf("%s\n", ANSI_NONE);
  }
}

word_t reg_str2val(const char *s, bool *success) {
  if (strcmp(s, "pc") == 0) {
    *success = true;
    return pc;
  }

  for (uint8_t i = 0; i < 32; i++) {
    if (strcmp(s, regs[i]) == 0) {
      *success = true;
      return gpr[i];
    }
  }
  return 0;
}