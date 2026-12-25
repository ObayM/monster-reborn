#include "../types/duel.h"

/* Confiscation: a card of the other player's hand goes to the graveyard */
GAME_FN(0x589a90, CDECLCALL, uint32_t, Run_Confiscation, (Effect *effect)) {
    if (effect->negated)
        return (uint32_t)effect & 0xffff0000u;
    uint32_t player = effect->player;
    uint32_t step = Ask_RunStep;
    if (step == 0x7f) {
        uint32_t index = Question_Result;
        return CALL(Hand_Discard, 1u - player, index, 1) & 0xffff0000u;
    }
    if (step == 0x80) {
        uint32_t victim = effect->targets[0] & 1;
        if (victim == player)
            return CALL(Question_Discard, victim, 1, 0, 0) & 0xffff0000u;
        return (CALL(Question_OpponentsHandCard, player) & 0xffff0000u) | 0x7f;
    }
    return (uint32_t)effect & 0xffff0000u;
}
