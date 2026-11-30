#include "../decomp.h"

/* calls 0x574900 with 0xb as the second argument */
GAME_FN(0x5797c0, CDECLCALL, uint32_t, sub_5797c0, (uint32_t a1, uint32_t a2, uint32_t a3)) {
    return CALL_CDECL(0x574900, a1, 0xb, a2, a3);
}
