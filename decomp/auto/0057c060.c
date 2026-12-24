#include "../decomp.h"

/* validates an encoded action against the table and the target's state word */
GAME_FN(0x57c060, CDECLCALL, uint32_t, sub_57c060, (uint8_t *param_1, uint32_t param_2)) {
    uint32_t category = (param_2 >> 8) & 0xff;
    uint32_t low = param_2 & 0xff;
    uint8_t *base = (uint8_t *)&GAME_VAR(uint8_t, 0xa55d74);
    uint32_t off;
    uint16_t w;
    uint32_t r;

    if ((int32_t)category < 5 || (int32_t)category > 10) {
        return 0;
    }

    off = (low & 1) * 0xd44 + category * 0x90;

    if ((FIELD(uint32_t, base, off) & 0xfff) == 0) {
        return 0;
    }
    if ((FIELD(uint8_t, base, off + 6) & 2) == 0) {
        return 0;
    }

    w = FIELD(uint16_t, base, off);
    r = CALL_CDECL(0x4025d0, (uint32_t)(w & 0xfff));
    if ((uint16_t)r == 0x15) {
        return 0;
    }

    w = FIELD(uint16_t, param_1, 2);
    if (low != (uint32_t)(w & 1)) {
        return 1;
    }
    if (category != ((uint32_t)(w >> 1) & 0x1f)) {
        return 1;
    }
    return 0;
}
