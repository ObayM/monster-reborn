#include "../types/duel.h"

GAME_FN(0x582080, CDECLCALL, uint32_t, CanUse_SoulExchange, (void)) {
    return DUEL.phase.phase == PHASE_MAIN1;
}
