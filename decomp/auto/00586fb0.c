#include "../decomp.h"

/* Posts an event for an object, queries a handler, then runs either a success or failure branch. */
GAME_FN(0x586fb0, CDECLCALL, uint16_t, sub_586fb0_586fb0, (uint32_t p))
{
    uint16_t w0, w1, w2;
    uint32_t out = p, offset, b, esi_val;
    int32_t ebx;
    
    if (FIELD(uint8_t, (void *)p, 4) & 4)
        return 0;

    w0 = FIELD(uint16_t, (void *)p, 2);
    (void)CALL_CDECL(0x5b9170, ((uint32_t)w0 << 15) | 0x94, (w0 >> 1) & 0x1f, 0, 0);

    if (CALL_CDECL(0x583470, p, 0, &out) == 0)
        return 0;

    ebx = (int32_t)CALL_CDECL(0x56a400, FIELD(uint8_t, (void *)p, 2) & 1);

    w1 = FIELD(uint16_t, (void *)p, 2);
    offset = (w1 & 1) * 0xd44 + ((w1 >> 1) & 0x1f) * 0x90;

    if ((FIELD(uint32_t, (void *)0xa55d74, offset) & 0xfff) != 0 &&
        (FIELD(uint8_t, (void *)0xa55d7a, offset) & 2) != 0 &&
        ebx >= 0) {
        (void)CALL_CDECL(0x577ca0, p, out & 0xff, (out >> 8) & 0xff,
                         1 - (out & 0xff), (uint32_t)ebx);
        w2 = FIELD(uint16_t, (void *)p, 2);
        b = w2 & 1;
        esi_val = (p & 0xffff0000u) | b;
        (void)CALL_CDECL(0x5749b0, b,
                         (((uint32_t)ebx & 0xff) << 8) | esi_val,
                         ((((uint32_t)w2 >> 1) & 0x1f) << 8) | esi_val,
                         5);
    } else {
        (void)CALL_CDECL(0x577c60, p, out & 0xff, (out >> 8) & 0xff);
    }
    return 0;
}
