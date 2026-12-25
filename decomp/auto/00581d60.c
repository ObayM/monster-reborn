#include "../types/duel.h"

/* only answers the trigger of a direct attack */
GAME_FN(0x581d60, CDECLCALL, uint32_t, CanUse_SebeksBlessing, (Effect *effect)) {
    if (effect->index != 14) return 0;

    uint32_t battle = Battle_State;
    if (effect->player != (battle & 1)) return 0;
    if (!(battle & 4)) return 0;

    uint16_t value = FIELD(uint16_t, effect, 0x10);
    if (CALL(Place_CanBeTargeted, battle & 1, (battle >> 8) & 7) == 0) return 0;
    return value != 0;
}
