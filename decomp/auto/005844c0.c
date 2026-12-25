#include "../decomp.h"

/* derives event flags from a 4-byte structure and returns the upper 16 bits of the post result */
GAME_FN(0x5844c0, CDECLCALL, uint32_t, sub_5844c0, (uint8_t *param)) {
    uint16_t w2 = *(uint16_t *)(param + 2);
    uint16_t w0 = *(uint16_t *)(param + 0);
    uint8_t al = (uint8_t)w2;
    uint32_t arg1 = (uint32_t)(w2 & 1);
    uint32_t arg2 = (uint32_t)w0;
    uint32_t arg3 = (((uint32_t)((al >> 1) & 0x1f)) << 8) | (uint32_t)(al & 1);
    uint32_t result = CALL(Event_Post_Flag, arg1, arg2, arg3, 0xc);
    return result & 0xffff0000u;
}
