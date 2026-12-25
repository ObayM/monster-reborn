#include "../types/duel.h"

/* Not during the battle phase */
GAME_FN(0x57fac0, CDECLCALL, uint32_t, CanUse_MutantMindmaster, (void)) {
    return DUEL.phase.phase != PHASE_BATTLE ? 1u : 0u;
}
