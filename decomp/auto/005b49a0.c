#include "../types/duel.h"

GAME_FN(0x5b49a0, CDECLCALL, uint32_t, Cpu_WantsSpaceTyphoon, (Effect *effect)) {
    return (int32_t)CALL(Field_CountSpells, effect->player ^ 1, 1, 0, 1) > 0;
}
