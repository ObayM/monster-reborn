#include "../decomp.h"

/* validates flags/state entries against several lookup tables and returns 0, 1, or 2 */
GAME_FN(0x57fb70, CDECLCALL, uint32_t, sub_57fb70, (uint8_t *p)) {
    uint32_t flags = FIELD(uint16_t, p, 0x2);

    if ((flags & 0x3000) != 0x1000) {
        return 1;
    }

    uint32_t bit0 = flags & 1;
    uint32_t bit14 = (flags >> 14) & 1;
    uint32_t selector = bit14 ^ bit0;

    uint32_t r = CALL(Place_AttachedTo, bit0, (flags >> 1) & 0x1f);
    if ((uint16_t)r == 0xffff) {
        return 0;
    }

    uint32_t low = r & 0xff;
    uint32_t high = (r >> 8) & 0xff;

    if (CALL(Place_CanTribute, selector, low, high) == 0) {
        return 0;
    }

    if (CALL(Field_CountFreeZones, selector) == 0) {
        if (low != selector) {
            return 0;
        }
        if (CALL(Zone_IsUsable, low, high) == 0) {
            return 0;
        }
    }

    if (CALL(Player_CanSpecialSummon, selector) == 0) {
        return 0;
    }

    uint32_t result = CALL(Deck_CountKind, selector, 0x170);
    return result != 0 ? 2 : 0;
}
