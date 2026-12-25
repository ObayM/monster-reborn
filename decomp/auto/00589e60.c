#include "../types/duel.h"

/* Giant Trunade: every spell and trap on the field goes back to the hand, the card itself excepted */
GAME_FN(0x589e60, CDECLCALL, uint16_t, Run_GiantTrunade, (Effect *effect)) {
    if (effect->negated) {
        return 0;
    }
    if (Ask_RunStep != 0x80) {
        return 0;
    }

    uint32_t zone = effect->player * 16 + effect->place;
    uint32_t mask = 0x07e007e0u ^ 1u << (zone & 31);    /* the spell and trap zones of both players */

    uint32_t result = CALL(Field_ReturnToHandBy, effect, mask);
    return (result & 0xffff0000u) | 0x7f;
}
