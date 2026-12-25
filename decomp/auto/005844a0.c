#include "../decomp.h"

/* invokes Player_Draw with a flag bit from the object and returns only the caller's high word */
GAME_FN(0x5844a0, CDECLCALL, uint32_t, sub_5844a0, (uint8_t *p)) {
    uint32_t result = CALL(Player_Draw, (uint32_t)(p[2] & 1), 1u);
    return result & 0xffff0000u;
}
