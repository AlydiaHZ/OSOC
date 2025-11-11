/***************************************************************************************
* Copyright (c) 2014-2024 Zihao Yu, Nanjing University
*
* NEMU is licensed under Mulan PSL v2.
* You can use this software according to the terms and conditions of the Mulan PSL v2.
* You may obtain a copy of Mulan PSL v2 at:
*          http://license.coscl.org.cn/MulanPSL2
*
* THIS SOFTWARE IS PROVIDED ON AN "AS IS" BASIS, WITHOUT WARRANTIES OF ANY KIND,
* EITHER EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO NON-INFRINGEMENT,
* MERCHANTABILITY OR FIT FOR A PARTICULAR PURPOSE.
*
* See the Mulan PSL v2 for more details.
***************************************************************************************/

#include <isa.h>
#include <cpu/cpu.h>
#include <readline/readline.h>
#include <readline/history.h>
#include "sdb.h"
#include "memory/paddr.h"

static int is_batch_mode = false;

void init_regex();

void init_wp_pool();

/* We use the `readline' library to provide more flexibility to read from stdin. */
static char *rl_gets() {
  static char *line_read = NULL;

  if (line_read) {
    free(line_read);
    line_read = NULL;
  }

  line_read = readline(ANSI_FMT("(nemu) ", ANSI_FG_BLUE));

  if (line_read && *line_read) {
    add_history(line_read);
  }

  return line_read;
}

static int cmd_c(char *args) {
  cpu_exec(-1);
  return 0;
}

static int cmd_q(char *args) {
  nemu_state.state = NEMU_QUIT;
  return -1;
}

static int cmd_si(char *args) {
  int steps = args ? strtoul(args, NULL, 0) : 1;
  cpu_exec(steps);
  return 0;
}

static int cmd_info(char *args) {
  if (!args) {
    puts("Unknown argument, please enter [r/w]");
  } else if (*args == 'r') {
    isa_reg_display();
  } else if (*args == 'w') {
    info_wp();
  } else {
    puts("Unknown argument, please enter [r/w]");
  }
  return 0;
}

static int cmd_x(char *args) {
  if (!args) {
    puts("Unknown argument. Usage: x [N] [EXPR]");
    return 1;
  }

  char *words_str = strtok(args, " ");
  char *addr_str = strtok(NULL, " ");
  if (!words_str || !addr_str) {
    puts("Unknown argument. Usage: x [N] [EXPR]");
    return 1;
  }

  int words = strtoul(words_str, NULL, 0);
  word_t addr = strtoul(addr_str, NULL, 0);

  for (int i = 0; i < words; i++) {
    printf("0x%08x\n", paddr_read(addr + i * 4, 4));
  }

  return 0;
}

static int cmd_p(char *args) {
  if (args == NULL) {
    puts("Unknown argument. Usage: p [expr]");
    return 1;
  }
  bool success;
  int32_t result = expr(args, &success);
  printf("result:\n0x%"
  PRIx32
  "\n%"
  PRId32
  "\n", result, result);
  return 0;
}

static int cmd_t(char *args) {
  if (args == NULL) {
    puts("Unknown argument. Usage: t [N]");
    return 1;
  }
  int num = atoi(args); // 测试数据数量
  char cmd[512];  // 存命令字符串的缓冲区

  // 拼接命令字符串
  sprintf(cmd,
          "/home/parallels/ysyx-workbench/nemu/tools/gen-expr/build/gen-expr"
          " %d > "
          "/home/parallels/ysyx-workbench/nemu/tools/gen-expr/build/input",
          num);
  int res = system(cmd);
  assert(res == 0);
  FILE *fp = fopen("/home/parallels/ysyx-workbench/nemu/tools/gen-expr/build/input", "r");
  assert(fp != NULL);

  char line[1024]; // 行缓冲
  int i = 0;
  int wrong_cnt = 0;
  while (fgets(line, sizeof(line), fp)) {
    int32_t answer = atoi(strtok(line, " "));
    char *expression = strtok(NULL, " ");

    // 删除换行符
    size_t len = strlen(expression);
    if (len > 0 && expression[len - 1] == '\n') {
      expression[len - 1] = '\0';
    }

    bool success;
    int32_t result = expr(expression, &success);

    ++i;
    if (answer != result) {
      wrong_cnt++;
      printf(ANSI_BG_YELLOW
      "No.%d"
      ANSI_NONE
      "\n"
      "expression: %s\n"
      "result: %d\n"
      "answer: %d\n"
      "\n", i, expression, result, answer);
    }
  }

  float success_rate = (1 - (float) wrong_cnt / i) * 100;
  printf("Total: %d\n"
         "Wrong: %d\n"
         "Success rate: %.2f%%\n", i, wrong_cnt, success_rate);

  fclose(fp);
  return 0;
}

static int cmd_w(char *args) {
  if (args == NULL) {
    puts("Unknown argument. Usage: w [expr]");
    return 1;
  }

  WP *wp = new_wp();
  wp->expr = strdup(args);

  bool success = true;
  uint32_t val = expr(args, &success);
  if (!success) {
    free_wp(wp);
    return 1;
  }

  wp->last_val = val;
  printf("Set watchpoint #%d: %s = 0x%x\n", wp->NO, wp->expr, wp->last_val);

  return 0;
}

static int cmd_d(char *args) {
  if (args == NULL) {
    puts("Unknown argument. Usage: d [N]");
    return 1;
  }

  int no = strtoul(args, NULL, 0);
  delete_wp(no);

  return 0;
}

static int cmd_help(char *args);

static struct {
  const char *name;
  const char *description;

  int (*handler)(char *);
} cmd_table[] = {
  {"help", "Display information about all supported commands",    cmd_help},
  {"c",    "Continue the execution of the program",               cmd_c},
  {"q",    "Exit NEMU",                                           cmd_q},
  {"si",   "Execute the program by step [N] times, default is 1", cmd_si},
  {"info", "Print register[r] or watchpoint[w] status",           cmd_info},
  {"x",    "Scan memory",                                         cmd_x},
  {"p",    "Evaluate expression",                                 cmd_p},
  {"t",    "Test watchpoint",                                     cmd_t},
  {"w",    "Set watchpoint",                                      cmd_w},
  {"d",    "Delete watchpoint",                                   cmd_d},
};

#define NR_CMD ARRLEN(cmd_table)

static int cmd_help(char *args) {
  /* extract the first argument */
  char *arg = strtok(NULL, " ");
  int i;

  if (arg == NULL) {
    /* no argument given */
    for (i = 0; i < NR_CMD; i++) {
      printf("%s - %s\n", cmd_table[i].name, cmd_table[i].description);
    }
  } else {
    for (i = 0; i < NR_CMD; i++) {
      if (strcmp(arg, cmd_table[i].name) == 0) {
        printf("%s - %s\n", cmd_table[i].name, cmd_table[i].description);
        return 0;
      }
    }
    printf("Unknown command '%s'\n", arg);
  }
  return 0;
}

void sdb_set_batch_mode() {
  is_batch_mode = true;
}

void sdb_mainloop() {
  if (is_batch_mode) {
    cmd_c(NULL);
    return;
  }

  for (char *str; (str = rl_gets()) != NULL;) {
    char *str_end = str + strlen(str);

    /* extract the first token as the command */
    char *cmd = strtok(str, " ");
    if (cmd == NULL) { continue; }

    /* treat the remaining string as the arguments,
     * which may need further parsing
     */
    char *args = cmd + strlen(cmd) + 1;
    if (args >= str_end) {
      args = NULL;
    }

#ifdef CONFIG_DEVICE
    extern void sdl_clear_event_queue();
    sdl_clear_event_queue();
#endif

    int i;
    for (i = 0; i < NR_CMD; i++) {
      if (strcmp(cmd, cmd_table[i].name) == 0) {
        if (cmd_table[i].handler(args) < 0) { return; }
        break;
      }
    }

    if (i == NR_CMD) { printf("Unknown command '%s'\n", cmd); }
  }
}

void init_sdb() {
  /* Compile the regular expressions. */
  init_regex();

  /* Initialize the watchpoint pool. */
  init_wp_pool();
}
