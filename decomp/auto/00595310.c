#include "../decomp.h"

/* Branch on a flag indexed by bit 0 of [a+2], then forward (a, b) to one of two handlers */
GAME_FN(0x595310, CDECLCALL, uint32_t, sub_595310, (uint32_t a, uint32_t b)) {
    uint32_t flags = (uint32_t)GAME_VAR(uint8_t, 0xa54e5c);
    uint32_t dl = (flags >> 1) & 3;
    uint32_t cl = *(uint8_t *)(a + 2) & 1;

    dl = (dl >> (cl & 31)) & 0xffff;
    if (dl & 1) {
        return CALL_CDECL(0x5b3fa0, a, b, 0x413);
    }
    return CALL_CDECL(0x593440, a, b);
}
