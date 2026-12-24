#include "../decomp.h"

/* checks whether a card matches a required count of active slots */
GAME_FN(0x5ab640, CDECLCALL, uint32_t, sub_5ab640, (uint32_t param_1, uint32_t param_2)) {
    uint32_t flag = CALL_CDECL(0x5709d0, param_1, 0x60f);
    if (CALL_CDECL(0x570b40, param_1) == 0)
        return 0;
    if (CALL_CDECL(0x570bb0, param_1) == 0)
        return 0;
    if (CALL_CDECL(0x56a000, param_1) == 0 && flag == 0)
        return 0;

    uint16_t id = (uint16_t)CALL_CDECL(0x4022e0, param_2);
    int32_t need;
    if (id == 0x5ea)
        need = 3;
    else if (id == 0x5eb)
        need = 2;
    else
        need = 1;

    if (flag != 0) {
        const uint8_t *base = (const uint8_t *)(0x00a55d74u + (param_1 & 1u) * 0xd44u);
        for (int i = 0; i < 5; i++) {
            const uint8_t *entry = base + (uint32_t)i * 0x90u;
            if ((*(const uint32_t *)entry & 0xfffu) != 0) {
                uint16_t cur = (uint16_t)CALL_CDECL(0x4022e0, param_2);
                uint32_t match;
                if (cur == 0x5ea) {
                    match = ((uint16_t)CALL_CDECL(0x56f6d0, param_1, (uint32_t)i) == 3);
                } else {
                    uint16_t a = (uint16_t)CALL_CDECL(0x56f9e0, param_1, (uint32_t)i);
                    uint16_t b = (uint16_t)CALL_CDECL(0x402650, param_2);
                    match = (a == b);
                }
                if (match) {
                    need--;
                    if (need == 0)
                        return 1;
                }
            }
        }
        return 0;
    }

    uint32_t v = CALL_CDECL(0x4022e0, param_2);
    uint32_t r = CALL_CDECL(0x599e30, param_1, v, 0);
    return ((int32_t)r >= need) ? 1 : 0;
}
