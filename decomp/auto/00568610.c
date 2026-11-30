#include "../decomp.h"

/* sets up a slot in the per-side table: zeroes it, copies the data in, tags it, then clears its bit in the side's mask */
GAME_FN(0x568610, CDECLCALL, void, sub_568610_568610, (uint32_t side, int32_t idx, uint32_t *src, uint32_t p4, uint32_t p5)) {
    uint32_t a = side & 1;
    uint32_t sideOff = a * 0xd44;
    uint32_t off = (uint32_t)idx * 0x90 + sideOff;
    uint8_t *slot = (uint8_t *)(0xa55d74 + off);
    uint32_t cmp;
    uint16_t w;
    uint32_t t;

    CALL_CDECL(0x5bddf0, slot, 0x90);
    CALL_CDECL(0x5675c0, slot, src);

    FIELD(uint16_t, slot, 4) = GAME_VAR(uint16_t, 0xa55d60);
    GAME_VAR(uint16_t, 0xa55d60) = (uint16_t)(GAME_VAR(uint16_t, 0xa55d60) + 1);

    w = FIELD(uint16_t, slot, 6);
    t = ((p5 & 1) | 0x100) << 1;
    FIELD(uint16_t, slot, 6) = (uint16_t)(((w & 0xfffc) ^ (p4 & 1)) | t);

    FIELD(uint32_t, (uint8_t *)(0xa55e00 + off), 0) |= 0x20000;

    cmp = (side != ((*src >> 12) & 1)) ? 1 : 0;
    CALL_CDECL(0x570710, side, idx, 0, cmp);

    GAME_VAR(uint16_t, 0xa55d70 + sideOff) &= (uint16_t)~(1u << ((uint32_t)idx & 31));
}
