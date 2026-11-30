#include "../decomp.h"

/* stores four params into globals, then tail-jumps to 0x541400 with the same args */
GAME_FN(0x493fb0, CDECLCALL, uint32_t, sub_493fb0, (uint32_t a, uint32_t b, uint32_t c, uint32_t d)) {
    GAME_VAR(uint32_t, 0x5f3484) = a;
    GAME_VAR(uint32_t, 0x5f3480) = b;
    GAME_VAR(uint32_t, 0x5f347c) = c;
    GAME_VAR(uint32_t, 0x5f3478) = d;
    return CALL_CDECL(0x541400, a, b, c, d);
}
