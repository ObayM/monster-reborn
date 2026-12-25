#include "../types/duel.h"

/* the player not behind this effect draws two cards */
GAME_FN(0x585d30, CDECLCALL, uint32_t, Run_ChainsawInsect, (Effect *effect)) {
    uint32_t player = 1 - effect->player;
    return CALL(Player_Draw, player, 2) & 0xffff0000u;
}
