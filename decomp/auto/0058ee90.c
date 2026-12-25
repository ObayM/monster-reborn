#include "../types/duel.h"

/* ColdWave: each player gets a mark that counts the turns until the spell wears off */
GAME_FN(0x58ee90, CDECLCALL, uint16_t, Run_ColdWave, (Effect *effect)) {
    uint32_t result;

    if (effect->negated)
        return 0;

    result = 0;
    for (uint32_t player = 0; player < 2; player++) {
        /* the high half of from is whatever the call before returned */
        uint32_t from = (result & 0xffff0000u) | effect->id;
        uint8_t count = (GAME_VAR(uint8_t, ADDR(Duel_Turn)) + 2) * 2 + effect->player;

        result = CALL(Player_AddMark, player, from, (uint32_t)count << 8 | 0x0d);
    }
    return result & 0xffff0000u;
}
