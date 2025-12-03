#include <utils.h>
#include <cpu/cpu.h>

NPC_State npc_state = {
  .state = NPC_STOP,
  .halt_ret = 1
};

int is_exit_status_bad() {
  return !((npc_state.state == NPC_END && npc_state.halt_ret == 0) ||
         (npc_state.state == NPC_QUIT));
}

extern "C" void ebreak() {
  npc_state.state = NPC_END;
  npc_state.halt_ret = gpr[10];
}
