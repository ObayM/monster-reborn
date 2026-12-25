#include "../types/duel.h"

/* both players need a monster to tribute */
GAME_FN(0x581330, CDECLCALL, uint32_t, CanUse_ShareThePain, (Effect *effect)) {
    if (CALL(Field_CountTributes, effect->player, 0xffffffff) == 0)
        return 0;
    return CALL(Field_CountTributes, effect->player ^ 1, 0xffffffff) != 0;
}
