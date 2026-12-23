#include "../decomp.h"

/* wrapper that forwards two arguments plus a zero to the method at 0x4879a0 on the global object */
GAME_FN(0x486ca0, CDECLCALL, uint32_t, sub_486ca0, (uint32_t a, uint32_t b)) {
    return CALL_THIS(0x4879a0, GAME_VAR(uint32_t, 0x5f3404), a, b, 0);
}
