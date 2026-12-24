#include "../decomp.h"

/* posts a random event, choosing one of two event ids depending on whether a parameter is non-zero */
GAME_FN(0x5797e0, CDECLCALL, uint32_t, sub_5797e0, (uint32_t param_1)) {
    uint32_t rnd;
    uint32_t id;

    rnd = CALL_CDECL(0x5c3c02);
    id = (param_1 != 0) ? 0x80c6u : 0x00c6u;
    return CALL_CDECL(0x5b9170, id, rnd, rnd >> 16, 0);
}
