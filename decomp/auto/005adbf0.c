#include "../decomp.h"

/* initializes a handful of frame/palette globals from parameters and refreshes state */
GAME_FN(0x5adbf0, CDECLCALL, void, sub_5adbf0_5adbf0, (uint32_t param_1, uint32_t param_2, uint32_t param_3, uint32_t param_4, uint32_t param_5)) {
    if ((int32_t)param_3 < 0)
        return;

    uint32_t u = ((uint32_t)(param_5 == 0) << 9) | (param_2 & 0xff) | 0x100;
    u = (u << 5) | (param_3 & 0x1f);
    u <<= 1;
    uint32_t c = u | ((GAME_VAR(uint32_t, 0xa55080) & 0xffff4000) ^ (param_1 & 1));

    if (param_4 == 0) {
        GAME_VAR(uint32_t, 0xa55080) = c & 0xf1ffffff;
    } else {
        uint32_t b4 = (param_4 >> 8) & 0xff;
        uint32_t b1 = (param_4 >> 16) & 0xff;
        uint32_t x = ((b1 & 0x10) << 1) | (b4 & 0x10);
        x = (x << 1) | (param_4 & 0x10);
        x = (x << 2) | (b1 & 7);
        x = (x << 2) | (b1 & 0x80);
        x = (x << 1) | (b4 & 0x87);
        x = (x << 1) | (param_4 & 0x80);
        x = (x << 2) | (param_4 & 7);
        x <<= 16;
        GAME_VAR(uint32_t, 0xa55080) = x | (c & 0x8000ffff);
    }

    uint32_t index = param_2 + 0x351 * (param_1 & 1);
    uint32_t src = 0xa56434 + index * 4;

    GAME_VAR(uint32_t, 0xa55084) = (GAME_VAR(uint32_t, 0xa55084) & 0xffff0000)
                                 | (*(uint32_t *)src & 0xfff);
    CALL_CDECL(0x5675c0, (uint32_t)0xa55088, src);

    uint16_t v = GAME_VAR(uint16_t, 0xa5508e);
    GAME_VAR(uint16_t, 0xa5508c) = 5;
    GAME_VAR(uint16_t, 0xa5508e) = (uint16_t)((v & 0xfffb) | 0x18);

    CALL_CDECL(0x59d040, param_1);
    CALL_CDECL(0x5ad8c0);
}
