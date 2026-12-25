#include "../decomp.h"
#include "../types/duel.h"

GAME_FN(0x5844a0, CDECLCALL, uint32_t, Run_DrawOne, (Effect *effect)) {
    return CALL(Player_Draw, effect->player, 1) & 0xffff0000u;
}
