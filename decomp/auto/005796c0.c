#include "../decomp.h"

/* resolves a card action for a side (param_1 & 1): fetches the slot's card, forces result 10 for a type-0x16/2 card, then posts the event */
GAME_FN(0x5796c0, CDECLCALL, uint32_t, sub_5796c0_5796c0, (uint32_t side, int32_t idx, uint32_t extra)) {
    uint32_t res = CALL_CDECL(0x56a400, side);
    uint32_t s = side & 1;
    uint32_t card = GAME_VAR(uint32_t, 0xa56434 + (uint32_t)(idx + (int32_t)(s * 0x351)) * 4) & 0xfff;
    if ((uint16_t)CALL_CDECL(0x4025d0, card) == 0x16) {
        if ((uint16_t)CALL_CDECL(0x402700, card) == 2) {
            if (GAME_VAR(uint32_t, 0xa56314 + s * 0x351 * 4) & 0xfff) {
                CALL_CDECL(0x577840, side, 10, 0, card);
            }
            res = 10;
        }
    }
    CALL_CDECL(0x59d040, side);
    uint32_t ex = extra & 0xff;
    uint32_t packed = ((res & 0xff) << 8) | ((uint32_t)idx & 0xff);
    uint32_t r = CALL_CDECL(0x4022e0, card, packed, ex);
    uint32_t flag = ((side != 0) ? 0x8000u : 0u) | 0xcf;
    CALL_CDECL(0x5b9170, flag, r, packed, ex);
    return res;
}
