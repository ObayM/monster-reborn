#include "../decomp.h"

/* forwards five arguments to a fixed object's method */
GAME_FN(0x5bf300, CDECLCALL, uint32_t, sub_5bf300, (uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5)) {
    return CALL_THIS(0x5bf330, GAME_VAR(uint32_t, 0xa53754), a1, a2, a3, a4, a5);
}
