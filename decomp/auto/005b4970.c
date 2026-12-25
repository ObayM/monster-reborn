#include "../types/duel.h"

GAME_FN(0x5b4970, CDECLCALL, uint32_t, Cpu_WantsFeatherDuster, (Effect *effect)) {
    return (int32_t)CALL(Field_CountSpells, effect->player ^ 1, 0, 0, 1) > 1;
}
