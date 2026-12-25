#include "../types/duel.h"

/* Monster Reincarnation: discarding a card is the cost, in every phase but the end phase */
GAME_FN(0x57dc10, CDECLCALL, uint32_t, Cost_MonsterReincarnation, (Effect *effect)) {
    if (DUEL.phase.phase != PHASE_END)
        CALL(Question_DiscardCost, effect->player, 1, 1, 0);
    return 1;
}
