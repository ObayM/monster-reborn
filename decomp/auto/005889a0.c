#include "../decomp.h"

/* validates a device/state descriptor and posts hardware events when the global state is 0x7f */
GAME_FN(0x5889a0, CDECLCALL, uint16_t, sub_5889a0, (uint8_t *param)) {
    if (param[4] & 4)
        return 0;
    uint16_t w2 = *(const uint16_t *)(param + 2);
    if (((param[6] ^ (uint8_t)w2) & 1) == 0)
        return 0;
    uint32_t sel = 1u - (uint32_t)(w2 & 1);
    if (*(const uint8_t *)(0xa55d68u + sel * 3396u) == 0)
        return 0;
    uint32_t st = GAME_VAR(uint8_t, 0xa55c8a);
    if (st == 0x7f) {
        if (CALL_CDECL(0x5aa440, 0x10000u) == 0)
            return 0x7f;
        uint32_t r = CALL_CDECL(0x5aa480);
        if (r == 0)
            return 0x7f;
        uint32_t up = r & 0xFFFF0000u;
        uint32_t p1 = up | ((uint32_t)(*(const uint16_t *)(param + 2) & 1) << 15) | 8u;
        uint32_t p2 = (uint32_t)*(const uint16_t *)0xa55044u;
        uint32_t p3 = up | (uint32_t)*(const uint8_t *)0xa55048u
                         | ((uint32_t)*(const uint8_t *)0xa5504cu << 8);
        CALL_CDECL(0x5b9170, p1, p2, p3, 0u);

        uint32_t a = GAME_VAR(uint32_t, 0xa55044);
        uint32_t b = GAME_VAR(uint32_t, 0xa55048);
        uint32_t c = GAME_VAR(uint32_t, 0xa5504c);
        r = CALL_CDECL(0x570230, a, b, c);
        CALL_CDECL(0x578430, 1u - (uint32_t)(param[2] & 1), r);

        a = GAME_VAR(uint32_t, 0xa55044);
        b = GAME_VAR(uint32_t, 0xa55048);
        c = GAME_VAR(uint32_t, 0xa5504c);
        r = CALL_CDECL(0x570230, a, b, c);
        r = CALL_CDECL(0x4022e0, r);

        uint32_t bit = (uint32_t)(param[2] & 1);
        uint32_t e1 = ((1u - bit) ? 0x8000u : 0u) | 0x1fu;
        CALL_CDECL(0x5b9170, e1, r, (uint32_t)(uint16_t)c, 0);
        return 0;
    }
    if (st == 0x80) {
        CALL_CDECL(0x5bf800, 0xf4u);
        return 0x7f;
    }
    return 0;
}
