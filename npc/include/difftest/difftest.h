#ifndef NPC_DIFFTEST_H
#define NPC_DIFFTEST_H

enum { DIFFTEST_TO_DUT, DIFFTEST_TO_REF };

void init_difftest(char *ref_so_file);

void difftest_step(paddr_t pc, paddr_t new_pc);

#endif //NPC_DIFFTEST_H
