#include "../types/duel.h"

/* Five monsters must be pickable from the graveyards, and no Dark Magician of Chaos may be active */
GAME_FN(0x583400, CDECLCALL, uint32_t, CanUse_BurialFromDifferentDimension, (Effect *effect)) {
    if ((int32_t)CALL(Field_CountActiveBoth, KIND_DARK_MAGICIAN_OF_CHAOS) > 0)
        return 0;
    return (int32_t)CALL(Selection_Build, effect->player, KIND_BURIAL_FROM_A_DIFFERENT_DIMENSION, 0) >= 5;
}
