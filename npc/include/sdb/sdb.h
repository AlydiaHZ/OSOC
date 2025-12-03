#ifndef NPC_SDB_H
#define NPC_SDB_H

void sdb_loop();

void init_sdb();

void init_wp_pool();

typedef struct watchpoint {
  int NO;
  struct watchpoint *next;
  char *expr;
  uint32_t last_val;
} WP;

word_t expr(char *e, bool *success);

WP *new_wp();

void free_wp(WP *inputWP);

bool comp_wp();

void info_wp();

void delete_wp(int no);

#endif //NPC_SDB_H
