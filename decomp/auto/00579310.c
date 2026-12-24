#include "../decomp.h"

/* forwards four arguments to subroutine 0x579330 with selector 0xb inserted */
GAME_FN(0x579310, CDECLCALL, uint32_t, sub_579310, (uint32_t p1, uint32_t p2, uint32_t p3, uint32_t p4)) {
    return CALL_CDECL(0x579330, p1, 0xb, p2, p3, p4);
}
