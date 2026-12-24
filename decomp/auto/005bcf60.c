#include "../decomp.h"

/* forwards three arguments to a tagged helper at 0x5bcc70 with selector 0xd */
GAME_FN(0x5bcf60, CDECLCALL, uint32_t, sub_5bcf60_5bcf60, (uint32_t p1, uint32_t p2, uint32_t p3)) {
    return CALL_CDECL(0x5bcc70, p1, 0xd, p2, p3);
}
