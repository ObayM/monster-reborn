#include "../decomp.h"

/* advances the global mode byte from 100-128 through its corresponding action and returns the previous mode */
GAME_FN(0x589eb0, CDECLCALL, uint32_t, StateStep_589eb0, (uint16_t *param_1, uint32_t param_2)) {
    uint16_t arr[6];
    uint8_t buf[256];
    uint16_t w1;
    uint32_t bit;
    uint32_t t;
    uint32_t v;
    uint32_t base;
    int i;

    if (FIELD(uint8_t, param_1, 4) & 4)
        return 0;

    switch (GAME_VAR(uint8_t, 0x00a55c8au)) {
    case 100:
        w1 = FIELD(uint16_t, param_1, 2);
        CALL_CDECL(0x005b9170, 0x60u | (((uint32_t)w1 << 15) & 0xffffu), 1u, 0u, 0u);
        return 99;

    case 122:
        bit = FIELD(uint8_t, param_1, 2) & 1u;
        CALL_CDECL(0x00578bb0, bit, 4u, 0u);
        return 100;

    case 123:
        bit = FIELD(uint8_t, param_1, 2) & 1u;
        v = CALL_CDECL(0x004022e0, (uint32_t)GAME_VAR(uint16_t, 0x00a57822u));
        CALL_CDECL(0x00576050, bit, v);
        v = CALL_CDECL(0x004022e0,
                       (uint32_t)GAME_VAR(uint16_t, 0x00a57822u),
                       (uint32_t)GAME_VAR(uint8_t, 0x00a55d68u + bit * 0x6a2u),
                       0u);
        w1 = FIELD(uint16_t, param_1, 2);
        CALL_CDECL(0x005b9170,
                   (v & 0xffff0000u) | (((uint32_t)w1 << 15) & 0xffffu) | 0x1fu,
                   v);
        return 122;

    case 124:
        bit = FIELD(uint8_t, param_1, 2) & 1u;
        t = (GAME_VAR(uint32_t, 0x00a54e5cu) >> 1) & 3u;
        if (((t >> bit) & 1u) == 0u) {
            v = CALL_CDECL(0x00402290, (uint32_t)GAME_VAR(uint16_t, 0x00a57822u));
            CALL_CDECL(0x005bdf40, (uint32_t)(uintptr_t)buf, 0x108u, v);
            CALL_CDECL(0x005bf800, (uint32_t)(uintptr_t)buf);
        }
        return 123;

    case 125:
        bit = FIELD(uint8_t, param_1, 2) & 1u;
        base = 0x00a56574u + bit * 0x6a2u;
        for (i = 0; i < 6; ++i) {
            arr[i] = (uint16_t)(GAME_VAR(uint16_t, base + (uint32_t)i * 4u) & 0x0fffu);
        }
        CALL_CDECL(0x005bcfe0,
                   1u - bit,
                   (uint32_t)FIELD(uint16_t, param_1, 0),
                   (uint32_t)(uintptr_t)arr,
                   5u);
        return 124;

    case 126:
        bit = FIELD(uint8_t, param_1, 2) & 1u;
        CALL_CDECL(0x005792a0, bit);
        return 125;

    case 127:
        bit = FIELD(uint8_t, param_1, 2) & 1u;
        v = CALL_CDECL(0x004022e0, (uint32_t)FIELD(uint16_t, param_1, 0), 0u);
        CALL_CDECL(0x0040c940, bit, 0xbu, v);
        return 126;

    case 128:
        v = CALL_CDECL(0x00581600, (uint32_t)(uintptr_t)param_1, param_2, 0u);
        if (v != 0u) {
            bit = FIELD(uint8_t, param_1, 2) & 1u;
            t = (GAME_VAR(uint32_t, 0x00a54e5cu) >> 1) & 3u;
            if (((t >> bit) & 1u) == 0u) {
                CALL_CDECL(0x005bf800, 0x2bu);
            }
            return 127;
        }
        return 0;

    default:
        return 0;
    }
}
