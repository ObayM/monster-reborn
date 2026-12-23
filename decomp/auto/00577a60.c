#include "../decomp.h"

/* returns whether bit (b << 4 | c) is set in the 13-id record for p1 */
GAME_FN(0x577a60, CDECLCALL, uint32_t, sub_577a60_577a60, (uint32_t p1, uint32_t p2, uint32_t p3)) {
    uint32_t mask = 1u << (((p2 << 4) + p3) & 31);
    uint32_t v = CALL_CDECL(0x576960, p1, mask, 0xd, 0);
    return (v & mask) != 0;
}
