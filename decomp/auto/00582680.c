#include "../types/duel.h"

/* Mask of Restrict must not be on the table, and the player must be able to special summon */
GAME_FN(0x582680, CDECLCALL, uint32_t, CanUse_TributeToSummon, (Effect *effect)) {
    if ((int32_t)CALL(Field_CountActiveBoth, KIND_MASK_OF_RESTRICT) > 0)
        return 0;
    return CALL(Player_CanSpecialSummon, effect->player) != 0;
}
