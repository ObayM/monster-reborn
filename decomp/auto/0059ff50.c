#include "../types/duel.h"

GAME_FN(0x59ff50, CDECLCALL, void, Menu_DoSearchCard, (uint32_t unused, uint32_t flag, uint32_t id)) {
    uint32_t found = CALL(EndPhase_FindSearchCard, unused, flag, id);
    if (found != 0) {
        CALL(Effect_Queue, found, 0, 0);
    }
    DUEL.menu.is_picked = 0;
}
