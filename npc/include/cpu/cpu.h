#ifndef NPC_CPU_H
#define NPC_CPU_H

#include "Vtop___024root.h"

extern VlUnpacked<IData, 32> gpr;

void init_cpu(int argc, char **argv);

int is_exit_status_bad();

void assert_fail_msg();

#endif //NPC_CPU_H
