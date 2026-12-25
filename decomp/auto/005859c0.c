#include "../cards.h"

GAME_FN(0x5859c0, CDECLCALL, uint32_t, Run_DrawTwo, (Effect *effect)) {
    return CALL(Player_Draw, effect->player, 2) & 0xffff0000u;
}
