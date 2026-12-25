#include "../types/duel.h"

/* Time Seal: the other player skips their next draw phase */
GAME_FN(0x58a140, CDECLCALL, uint32_t, Run_TimeSeal, (Effect *effect)) {
    uint32_t result = (uint32_t)effect;

    if (!effect->negated)
        result = CALL(Player_ChangeFlag, 1 - effect->player, PLAYER_FLAG_SKIP_DRAW, 1);

    return result & 0xffff0000u;
}
