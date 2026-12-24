#include "../decomp.h"

GAME_FN(0x577aa0, CDECLCALL, uint32_t, sub_577aa0_577aa0, (uint32_t p1, uint32_t p2)) {
    return CALL_CDECL(0x576960, (uint16_t *)p1, p2, 0xd, 0);
}
