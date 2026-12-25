#include "../decomp.h"

/* Checks side/unit state and returns a one-bit flag derived from game data. */
GAME_FN(0x57b2e0, CDECLCALL, uint32_t, sub_57b2e0, (uint8_t *param_1, uint32_t param_2)) {
    uint32_t side = (param_2 >> 8) & 0xff;
    uint32_t sub = param_2 & 0xff;

    if (side >= 5)
        return 0;

    if (sub == (uint32_t)(param_1[2] & 1))
        return 0;

    uint32_t idx = side * 0x90 + (sub & 1) * 0xd44;
    uint8_t *slot = (uint8_t *)Place_Card + idx;

    if ((*(uint32_t *)slot & 0xfff) == 0)
        return 0;

    if ((slot[6] & 2) == 0)
        return 0;

    uint32_t r = CALL(Place_CanBeTargeted, sub, side);
    if (r == 0)
        return 0;

    uint32_t value = (r & 0xffff0000u) | (uint32_t)*(uint16_t *)param_1;
    uint32_t bits = CALL(Card_Type, value);
    if ((uint16_t)bits == 0x16) {
        if (CALL(Monster_IgnoresSpells, sub, side) != 0)
            return 0;
    }

    return ((uint32_t)slot[6] & 1u) ^ 1u;
}
