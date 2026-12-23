#include "../decomp.h"

/* builds a small local parameter block from a table entry and fields of arg1, then forwards it to 0x57e650 */
GAME_FN(0x57e3c0, CDECLCALL, uint32_t, sub_57e3c0, (uint32_t arg1, uint32_t arg2, uint32_t arg3)) {
    uint32_t idx = arg3 + (arg2 & 1u) * 0x351u;
    uint32_t v = ((const uint32_t *)0xa56434u)[idx];
    uint16_t loc[10] = {0};
    const uint8_t *p1 = (const uint8_t *)arg1;
    uint16_t c = (uint16_t)((arg2 & 1u) | 0x16u);
    uint16_t pword;
    uint16_t si;
    uint32_t top;
    uint32_t b12;

    loc[0] = (uint16_t)(v & 0xfffu);

    pword = *(const uint16_t *)(p1 + 2);
    si = (uint16_t)((pword ^ c) & 0xfc0u);
    loc[1] = (uint16_t)(c ^ si);

    top = (v >> 24) & 0x7fu;
    b12 = (v >> 12) & 1u;
    loc[2] = (uint16_t)(((b12 + top * 2u) << 5) & 0x1fe0u);

    loc[8] = *(const uint16_t *)(p1 + 0x10);
    loc[9] = *(const uint16_t *)(p1 + 0x12);

    return CALL_CDECL(0x57e650, &loc[0], arg1);
}
