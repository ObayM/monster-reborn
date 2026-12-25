#include "../decomp.h"

GAME_FN(0x5844a0, CDECLCALL, uint32_t, Run_DrawOne, (uint8_t *p)) {
    uint32_t result = CALL(Player_Draw, (uint32_t)(p[2] & 1), 1u);
    return result & 0xffff0000u;
}
