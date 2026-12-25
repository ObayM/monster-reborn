#include "../types/duel.h"

/* The effect of a set card that was attacked may be used when the card lies in defense position. */
GAME_FN(0x582140, CDECLCALL, uint32_t, CanUse_WhenSetAttacked, (Effect *effect)) {
    uint16_t from = effect->from;

    if ((from & 0xfc0) != 0x4c0)
        return 0;
    if (FIELD(uint8_t, effect, 0x10) == FIELD(uint8_t, effect, 0x12))
        return 0;

    uint32_t index = (from & 1) * 0xd44 + ((from >> 1) & 0x1f) * 0x90;
    return *(uint8_t *)(ADDR(Place_Flags) + index) & 1;
}
