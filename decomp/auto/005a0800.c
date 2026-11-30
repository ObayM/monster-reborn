#include "../decomp.h"

/* builds a 20-byte request record from (id, flag, index) and a table lookup, then submits it */
GAME_FN(0x5a0800, CDECLCALL, uint32_t, sub_5a0800_5a0800, (uint32_t p1, uint32_t p2, int32_t p3)) {
    uint16_t rec[10];
    uint32_t v;
    int i;

    if (CALL_CDECL(0x402690, p1) == 0) return 0;
    if (CALL_CDECL(0x568030, p1 & 0xffff) == 0) return 0;

    for (i = 0; i < 10; i++) rec[i] = 0;
    rec[0] = (uint16_t)p1;
    rec[1] = (uint16_t)((p2 & 1) | ((((uint32_t)p3 & 0x1f) | 0x800) << 1));
    v = GAME_VAR(uint32_t, 0xa55d74 + (uint32_t)(p3 * 0x24 + (int32_t)(p2 & 1) * 0x351) * 4);
    rec[2] = (uint16_t)((((v >> 12) & 1) + ((v >> 24) & 0x7f) * 2) << 5) & 0x1fe0;
    CALL_CDECL(0x45e240, 4);
    return CALL_CDECL(0x57e490, (uint32_t)rec, 0);
}
