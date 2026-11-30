#include "../decomp.h"

#define BD80_SLOT(p, i) GAME_VAR(uint32_t, 0xa55d74 + ((uint32_t)(p) & 1) * 0xd44 + (uint32_t)(i) * 0x90)
#define BD80_FLAG(p, i) GAME_VAR(uint8_t, 0xa55d7a + ((uint32_t)(p) & 1) * 0xd44 + (uint32_t)(i) * 0x90)
#define BD80_BITS(v) ((((uint32_t)(v) >> 0xc) & 1) + (((uint32_t)(v) >> 0x18) & 0x7f) * 2)

/* checks whether a card slot passes a series of condition tests; returns 0/1 */
GAME_FN(0x56bd80, CDECLCALL, uint32_t, sub_56bd80, (uint32_t p1, uint32_t p2, uint32_t p3, uint32_t p4)) {
    uint32_t a = BD80_SLOT(p1, p2) & 0xfff;
    uint32_t b = BD80_SLOT(p3, p4) & 0xfff;
    if (b == 0) {
        return 0;
    }
    if ((int16_t)CALL_CDECL(0x4022e0, b) == 0x52e
        && CALL_CDECL(0x56b220, 0x14d) != 0
        && (BD80_FLAG(p3, p4) & 2) != 0
        && CALL_CDECL(0x56b440, b, BD80_BITS(BD80_SLOT(p3, p4))) == 0) {
        return 0;
    }
    if (CALL_CDECL(0x56c460, p1, p2) == 0 && (int32_t)CALL_CDECL(0x56dcc0, p3, 0x422) > 0) {
        return CALL_CDECL(0x56d740, p3, p4, 0x422);
    }
    if (CALL_CDECL(0x5675f0, a) != 0
        && CALL_CDECL(0x56b440, a, BD80_BITS(BD80_SLOT(p1, p2))) == 0
        && CALL_CDECL(0x56a780, p3) != 0) {
        if ((BD80_FLAG(p3, p4) & 2) != 0
            && CALL_CDECL(0x5675f0, b) != 0
            && CALL_CDECL(0x56b440, b, BD80_BITS(BD80_SLOT(p3, p4))) == 0) {
            return 1;
        }
        return 0;
    }
    return 1;
}
