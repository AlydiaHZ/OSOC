#include <utils.h>
#include <cpu/cpu.h>

NPCState npc_state = {.state = NPC_STOP};

int is_exit_status_bad() {
  int good = (npc_state.state == NPC_END && npc_state.halt_ret == 0) ||
             (npc_state.state == NPC_QUIT);
  return !good;
}

extern "C" {
void ebreak() {
  npc_state.state = NPC_END;
  npc_state.halt_ret = gpr[10];
}
}