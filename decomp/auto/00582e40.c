#include "../types/duel.h"

GAME_FN(0x582e40, CDECLCALL, uint32_t, CanUse_ByTributingTwo, (Effect *effect)) {
    return (int32_t)CALL(Field_CountTributes, effect->player, 0xffffffff) > 1;
}
