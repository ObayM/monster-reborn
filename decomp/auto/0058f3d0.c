#include "../cards.h"

/* Ground Collapse: while its card is still where it was played, mark the empty zones it named */
GAME_FN(0x58f3d0, CDECLCALL, uint16_t, Run_GroundCollapse, (Effect *effect))
{
    uint32_t place = EFFECT_AT(effect) >> 1 & 0x1f;
    if (FIELD(uint8_t, effect, 4) & 4 || ID(PLACE(OWNER(effect), place)) != EFFECT_ID(effect) ||
        (FIELD(uint16_t, effect, 4) & 0xe000) != 0x4000) return 0;

    for (uint8_t *target = (uint8_t *)effect->targets; target < (uint8_t *)effect->targets + 4; target += 2)
        if (!ID(PLACE(target[0], target[1])))
            CALL(Player_AddMark, target[0], (EFFECT_AT(effect) >> 1 & 0x1f) << 8 | OWNER(effect), target[1] << 8 | 2);
    return 0;
}
