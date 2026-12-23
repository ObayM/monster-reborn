#include "../decomp.h"

GAME_FN(0x5be8e0, CDECLCALL, void, sub_5be8e0, (uint32_t param)) {
    uint16_t *tbl = &GAME_VAR(uint16_t, 0xa53ccc);
    uint16_t *list = &GAME_VAR(uint16_t, 0xa54e60);
    uint32_t idx;
    uint32_t w;
    uint32_t val;
    uint32_t count;

    CALL_CDECL(0x5be820, param);
    if (CALL_CDECL(0x5be1f0, param) != 0 && GAME_VAR(uint16_t, 0xa54f3c) < 0x50) {
        idx = param & 0xffff;
        w = tbl[idx];
        val = ((((w & 0xff00) + 0x100) ^ w) & 0x300) ^ w;
        count = GAME_VAR(uint16_t, 0xa54f3c) & 0xffff;
        tbl[idx] = (uint16_t)val;
        list[count] = (uint16_t)param;
        GAME_VAR(uint16_t, 0xa54f3c) = (uint16_t)(GAME_VAR(uint16_t, 0xa54f3c) + 1);
    }
}
