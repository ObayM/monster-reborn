#include "../types/duel.h"

/* Delinquent Duo: the other player discards one card of their choice and one at random */
GAME_FN(0x589b10, CDECLCALL, uint32_t, Run_DelinquentDuo, (Effect *effect)) {
    if (effect->negated)
        return 0;
    uint32_t player = effect->targets[0] & 1;
    uint32_t step = Ask_RunStep;
    if (step == 0x7f)
        return (CALL(Question_Discard, player, 1, 0, 1) & 0xffff0000u) | 0x7e;
    if (step == 0x80)
        return (CALL(Question_DiscardRandom, player, 1, 1) & 0xffff0000u) | 0x7f;
    return 0;
}
