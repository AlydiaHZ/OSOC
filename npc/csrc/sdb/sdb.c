#include <cpu/cpu.h>
#include <common.h>
#include <memory/paddr.h>
#include <readline/readline.h>
#include <register/register.h>
#include <readline/history.h>
#include <utils.h>
#include <sdb/sdb.h>

bool batch_mode = false;

static int cmd_c(char *args) {
  sim_start(-1);
  return 0;
}

static int cmd_q(char *args) {
  npc_state.state = NPC_QUIT;
  return -1;
}

static int cmd_si(char *args) {
  int steps = args ? strtoul(args, NULL, 0) : 1;
  sim_start(steps);
  return 0;
}

static int cmd_info(char *args) {
  if (!args) {
    puts("Unknown argument, please enter [r/w]");
  } else if (*args == 'r') {
    reg_display();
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

typedef int (*cmd_T)(char *args);

struct {
  const char *name;
  int (*cmd_T)(char *);
} cmd_table[] = {
  {"c", cmd_c},
  {"q", cmd_q},
  {"si", cmd_si},
  {"x", cmd_x},
  {"w", cmd_w},
  {"d", cmd_d},
  {"info", cmd_info}
};

#define cmd_table_len ARRLEN(cmd_table)

void sdb_loop() {
  if (batch_mode) {
    cmd_c(NULL);
    return;
  }

  char *input;
  while ((input = readline(ANSI_FMT("<npc> ", ANSI_FG_BLUE))) != NULL) {
    if (*input) add_history(input);

    char *cmd = strtok(input, " ");
    char *args = strtok(NULL, "");
    if (cmd == NULL) continue;

    int i;
    for (i = 0; i < cmd_table_len; i++) {
      if (strcmp(cmd_table[i].name, cmd) == 0) {
        if (cmd_table[i].cmd_T(args) < 0) return;
        break;
      }
    }
    if (i == cmd_table_len) Error("Unknown command %s", input);
    free(input);
  }
}

void init_regex();

void init_sdb() {
  init_regex();

  init_wp_pool();
}