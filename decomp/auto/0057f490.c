#include "../types/duel.h"

GAME_FN(0x57f490, CDECLCALL, uint32_t, CanUse_ByTributing, (Effect *effect, uint32_t unused, Effect *cause)) {
    if (cause) return 0;
    return (int32_t)CALL(Field_CountTributes, effect->player, 0xffffffff) > 0;
}
