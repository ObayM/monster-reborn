#include "../decomp.h"

/* what Dark Hole hits, protection from being chosen doesn't help */
GAME_FN(0x57a820, CDECLCALL, uint32_t, Target_AllMonsters, (const uint16_t *param_1, uint32_t param_2)) {
    uint32_t side = (param_2 >> 8) & 0xffu;
    uint32_t low = param_2 & 0xffu;
    uint32_t packed;
    uint32_t result;

    if (side >= 5u) {
        return 0;
    }

    packed = (param_2 & 0xffff0000u) | (uint32_t)*param_1;
    result = CALL(Card_Type, packed);
    if ((result & 0xffffu) == 0x16u) {
        if (CALL(Monster_IgnoresSpells, low, side) != 0) {
            return 0;
        }
    }

    result = GAME_VAR(uint32_t, ADDR(Place_Card) + side * 0x90u + (param_2 & 1u) * 0xd44u);
    return ((result & 0xfffu) != 0) ? 1u : 0u;
}
