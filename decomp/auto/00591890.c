#include "../types/duel.h"

GAME_FN(0x591890, CDECLCALL, uint32_t, Run_SpiritElimination, (Effect *effect)) {
    uint32_t result = (uint32_t)effect;
    if (!effect->negated) {
        result = CALL(Player_AddMark, effect->player, effect->id, 3);
    }
    return result & 0xffff0000u;
}
