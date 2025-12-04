#ifndef NPC_CPU_H
#define NPC_CPU_H

#include "Vtop___024root.h"

extern VlUnpacked<IData, 32> gpr;
extern uint32_t pc;

void init_cpu(int argc, char **argv);

void sim_start(uint64_t n);

void sim_exit();

int is_exit_status_bad();

void assert_fail_msg();

#endif //NPC_CPU_H
