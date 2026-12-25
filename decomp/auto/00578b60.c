#include "../decomp.h"

GAME_FN(0x578b60, CDECLCALL, uint32_t, Player_Draw, (uint32_t param_1, uint32_t param_2)) {
    return CALL(Player_DrawCards, param_1, param_2, 0);
}
