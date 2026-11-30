#include "../decomp.h"

/* CRT small-block heap: allocate a new region descriptor (0x14 bytes) with its 0x41c4 header and 1MB reserved address range */
GAME_FN(0x5ca922, CDECLCALL, uint32_t *, sbh_AllocNewRegion_5ca922, (void)) {
    uint32_t *r;
    uint32_t cnt = GAME_VAR(uint32_t, 0xa596f4);
    uint32_t cap = GAME_VAR(uint32_t, 0xa596e4);
    if (cnt == cap) {
        uint32_t p = CALL_STD(GAME_VAR(uint32_t, 0x5da120), GAME_VAR(uint32_t, 0xa596fc), 0, GAME_VAR(uint32_t, 0xa596f8), (cap * 5 + 0x50) << 2);
        if (p == 0) {
            return (uint32_t *)0;
        }
        GAME_VAR(uint32_t, 0xa596e4) += 0x10;
        GAME_VAR(uint32_t, 0xa596f8) = p;
        cnt = GAME_VAR(uint32_t, 0xa596f4);
    }
    r = (uint32_t *)(GAME_VAR(uint32_t, 0xa596f8) + cnt * 0x14);
    {
        uint32_t h = CALL_STD(GAME_VAR(uint32_t, 0x5da164), GAME_VAR(uint32_t, 0xa596fc), 8, 0x41c4);
        r[4] = h;
        if (h == 0) {
            return (uint32_t *)0;
        }
    }
    {
        uint32_t v = CALL_STD(GAME_VAR(uint32_t, 0x5da204), 0, 0x100000, 0x2000, 4);
        r[3] = v;
        if (v == 0) {
            CALL_STD(GAME_VAR(uint32_t, 0x5da168), GAME_VAR(uint32_t, 0xa596fc), 0, r[4]);
            return (uint32_t *)0;
        }
    }
    r[2] = 0xffffffff;
    r[0] = 0;
    r[1] = 0;
    GAME_VAR(uint32_t, 0xa596f4) += 1;
    *(uint32_t *)r[4] = 0xffffffff;
    return r;
}
