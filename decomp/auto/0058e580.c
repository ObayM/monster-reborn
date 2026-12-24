#include "../decomp.h"

/* validates the card/unit attributes and runs the corresponding dispatch sequence */
GAME_FN(0x58e580, CDECLCALL, uint32_t, sub_58e580, (uint8_t *self)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t *pOut = (uint32_t *)(frame + 0x10);
    uint32_t r, bit, h, outv, lo, hi, bit576, bitA, bitB, arg2, arg3;

    r = CALL_CDECL(0x568ad0,
                   (uint32_t)(FIELD(uint8_t, self, 2) & 1),
                   (uint32_t)((FIELD(uint16_t, self, 4) >> 5) & 0xff));
    if ((int32_t)r < 0)
        return r & 0xffff0000u;

    bit = FIELD(uint8_t, self, 2) & 1;
    r = CALL_CDECL(0x56a400, bit);
    if (r == 0xffffffffu)
        return 0xffff0000u;

    if (CALL_CDECL(0x583470, self, 0, pOut) == 0)
        return 0;

    outv = *pOut;
    lo = outv & 0xff;
    hi = (outv >> 8) & 0xff;
    *(uint32_t *)(frame + 0x4) = lo;

    if (CALL_CDECL(0x59dc50, self, lo, hi) == 0)
        return 0;

    bit = FIELD(uint8_t, self, 2) & 1;
    h = CALL_CDECL(0x56a400, bit);

    bit576 = FIELD(uint8_t, self, 2) & 1;
    r = (FIELD(uint16_t, self, 4) >> 5) & 0xff;
    *(uint32_t *)(frame + 0x8) = h;
    CALL_CDECL(0x576110, bit576, 0xe, r, bit576, h, 1, 0);

    bitA = FIELD(uint8_t, self, 2) & 1;
    arg3 = (uint32_t)*(uint8_t *)(frame + 0x4) | (hi << 8);
    bitB = FIELD(uint8_t, self, 2) & 1;
    arg2 = bitA | ((uint32_t)*(uint8_t *)(frame + 0x8) << 8);
    r = CALL_CDECL(0x574990, bitB, arg2, arg3);
    return r & 0xffff0000u;
}
