#include "../types/duel.h"

GAME_FN(0x5b4ae0, CDECLCALL, uint32_t, Cpu_WantsHeavyStorm, (Effect *effect)) {
    uint32_t player = effect->player;
    int32_t opponents = (int32_t)CALL(Field_CountSpells, player ^ 1, 0, 0, 1);
    int32_t own = (int32_t)CALL(Field_CountSpells, player, 0, 0, 1);
    return opponents > own;
}
