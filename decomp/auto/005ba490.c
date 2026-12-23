#include "../decomp.h"

GAME_FN(0x5ba490, CDECLCALL, uint32_t, sub_5ba490, (uint32_t p1, uint32_t p2, uint32_t p3)) {
    uint32_t r = CALL_CDECL(0x57ee80, p1, p2, p3);
    if (r != 0) {
        CALL_CDECL(0x5ba310, 0, p1, p2, p3);
        return 1;
    }
    return 0;
}
