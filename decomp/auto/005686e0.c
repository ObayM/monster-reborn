#include "../decomp.h"

/* Initialises a 0x90-byte entry in the per-side table at 0xa55d74 from a source record, stamps it with a running counter, and sets a flag on some cards */
GAME_FN(0x5686e0, CDECLCALL, void, sub_5686e0_5686e0, (uint32_t side, int32_t idx, uint32_t *src, int32_t flag)) {
    uint8_t *e = (uint8_t *)0xa55d74 + (uint32_t)idx * 0x90 + (side & 1) * 0xd44;
    uint32_t id = (uint16_t)(FIELD(uint16_t, src, 0) & 0xfff);
    uint16_t t;
    uint16_t v;

    CALL_CDECL(0x5bddf0, e, 0x90);
    CALL_CDECL(0x5675c0, e, src);
    FIELD(uint16_t, e, 4) = GAME_VAR(uint16_t, 0xa55d60);
    GAME_VAR(uint16_t, 0xa55d60) = (uint16_t)(GAME_VAR(uint16_t, 0xa55d60) + 1);
    t = FIELD(uint16_t, e, 6);
    v = (uint16_t)((((uint32_t)flag & 1) << 1) | (t & 0xfbc0));
    FIELD(uint16_t, e, 8) = 0;
    FIELD(uint16_t, e, 6) = v;
    CALL_CDECL(0x570710, side, (uint32_t)idx, 0, (uint32_t)(side != ((*src >> 12) & 1)));
    if (flag == 0) {
        if ((uint16_t)CALL_CDECL(0x4025d0, id) == 0x16) {
            if ((uint16_t)CALL_CDECL(0x402700, id) != 5) {
                if (CALL_CDECL(0x5699c0, 0x49c) == 0) {
                    FIELD(uint8_t, e, 7) = (uint8_t)(FIELD(uint8_t, e, 7) | 4);
                }
            }
        }
    }
}
