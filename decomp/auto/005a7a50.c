#include "../decomp.h"

/* scans a 128-entry state table for the card matching id 0x428, posting events / updating the packed state word at 0xa57800 */
GAME_FN(0x5a7a50, CDECLCALL, uint32_t, sub_5a7a50, (uint32_t param_1)) {
    uint32_t g;
    uint32_t nr;
    uint32_t ea;
    uint32_t idx;
    uint32_t val;
    uint32_t id;
    uint32_t r;
    uint32_t e;
    uint16_t w;
    uint8_t buf[256] = {0};

    g = GAME_VAR(uint32_t, 0xa57800);
    nr = (g >> 8) & 0x7f;
    if (nr != 0) {
        if (GAME_VAR(uint16_t, 0xa558b4) == 0)
            return 1;
        ea = param_1 & 1;
        idx = nr * 0x24 + ea * 0x351;
        id = ((uint32_t *)0xa55d74)[idx] & 0xfff;
        CALL_CDECL(0x5b9170, (param_1 != 0 ? 0x8000u : 0u) | 0x91u, nr, 0, 0);
        val = ((uint32_t *)0xa55d74)[idx];
        CALL_CDECL(0x5ba860,
                   ((((nr & 0x1f) | (param_1 << 15)) << 16) | id),
                   ((val >> 12) & 1) + (((val >> 24) & 0x7f) << 1));
        g = GAME_VAR(uint32_t, 0xa57800);
        GAME_VAR(uint32_t, 0xa57800) = (g & 0xffff0000u) | (g & 0x80ffu);
        return 0;
    }
    g = GAME_VAR(uint32_t, 0xa57800);
    GAME_VAR(uint32_t, 0xa57800) = (g & 0xffff0000u) | (((g & 0x85ffu) | 0x500u) & 0xffffu);
    for (;;) {
        g = GAME_VAR(uint32_t, 0xa57800);
        if ((g & 0x7f00u) >= 0xa00u)
            return 1;
        ea = param_1 & 1;
        nr = (g >> 8) & 0x7f;
        idx = nr * 0x24 + ea * 0x351;
        id = ((uint32_t *)0xa55d74)[idx] & 0xfff;
        r = CALL_CDECL(0x4022e0, id);
        if ((uint16_t)r == 0x428) {
            r = CALL_CDECL(0x57ed20, param_1, nr, id);
            if (r != 0) {
                uint8_t b = GAME_VAR(uint8_t, 0xa54e5c);
                e = (uint32_t)(b >> 1) & 3u;
                if ((e >> (param_1 & 31)) & 1u) {
                    GAME_VAR(uint16_t, 0xa558b4) = 1;
                    return 0;
                }
                w = *(uint16_t *)((uint32_t *)0xa55d74 + idx);
                id = w & 0xfff;
                r = CALL_CDECL(0x402290, id);
                CALL_CDECL(0x5bdf40, buf, 0xfa, r);
                CALL_CDECL(0x5bf800, buf);
                CALL_CDECL(0x5bf9a0, 1, 0);
                return 0;
            }
        }
        g = GAME_VAR(uint32_t, 0xa57800);
        {
            uint32_t t = (((g & 0xff00u) + 0x100u) ^ g) & 0x7f00u;
            GAME_VAR(uint32_t, 0xa57800) = (g & 0xffff0000u) | ((g ^ t) & 0xffffu);
        }
    }
}
