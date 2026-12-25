#include "../types/duel.h"

GAME_FN(0x57f510, CDECLCALL, uint32_t, CanUse_AxeOfDespair, (Effect *effect)) {
    if (effect->part == 2) return CALL(Field_CountTributes, effect->player, 0xffffffff) ? 2 : 0;
    return 1;
}
