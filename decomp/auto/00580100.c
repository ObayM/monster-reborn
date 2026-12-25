#include "../decomp.h"

/* validates a player/state selector and required card counts; returns 2 when the final card is present */
GAME_FN(0x580100, CDECLCALL, int32_t, sub_580100, (uint32_t param_1, uint32_t param_2, uint32_t param_3)) {
    (void)param_2;
    uint32_t flags = (uint32_t)FIELD(uint16_t, (uint8_t *)param_1, 2);
    uint32_t bit0 = flags & 1u;
    uint32_t selector = ((flags >> 14) & 1u) ^ bit0;

    if (param_3 != 0) {
        return 0;
    }

    uint32_t field = (flags >> 1) & 0x1fu;
    if (CALL(sub_56a140, selector, bit0, field) == 0) {
        return 0;
    }

    int32_t active = (int32_t)CALL(CountActiveSlots_56a000, selector);
    uint32_t currentBit0 = (uint32_t)FIELD(uint8_t, (uint8_t *)param_1, 2) & 1u;
    int32_t needed = (int32_t)((selector != currentBit0 ? 1u : 0u) + 2u);
    if (active < needed) {
        return 0;
    }

    if (CALL(sub_570b40, selector) == 0) {
        return 0;
    }
    if (CALL(Player_CountCardsWithId_56cbd0, selector, 0x2e1) == 0) {
        return 0;
    }
    if (CALL(Player_CountCardsWithId_56cbd0, selector, 0x2f4) == 0) {
        return 0;
    }

    uint32_t count = CALL(Player_CountCardsWithId_56cbd0, selector, 0x320);
    return (count != 0) ? 2 : 0;
}
