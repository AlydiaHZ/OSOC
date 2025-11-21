#include "utils.h"

NPCState npc_state = {.state = NPC_STOP};

extern "C" {
void ebreak() {
  npc_state.state = NPC_END;
}
}