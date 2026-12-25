#include "../decomp.h"

GAME_FN(0x578b60, CDECLCALL, uint32_t, Player_Draw, (uint32_t player, uint32_t count)) {
    return CALL(Player_DrawCards, player, count, 0);
}
