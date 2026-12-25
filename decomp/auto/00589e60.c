#include "../cards.h"

/* Giant Trunade: every spell and trap on the field goes back to the hand, the card itself excepted */
GAME_FN(0x589e60, CDECLCALL, uint16_t, Run_GiantTrunade, (Effect *effect)) {
    uint32_t at, zone, mask, r;

    if (effect->negated)
        return 0;
    if (Ask_RunStep != 0x80)
        return 0;

    at = effect->from;
    zone = (at >> 1 & 0x1f) + (at & 1) * 16;
    mask = 0x07e007e0u ^ 1u << (zone & 31);

    r = CALL(Field_ReturnToHandBy, effect, mask);
    return (r & 0xffff0000u) | 0x7fu;
}
