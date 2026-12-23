#include "../decomp.h"

/* forwards (p1, p2, 0xb, 0) to sub_576960 */
GAME_FN(0x577a40, CDECLCALL, uint32_t, sub_577a40_577a40, (uint32_t p1, uint32_t p2)) {
    return CALL_CDECL(0x576960, p1, p2, 0xb, 0);
}
