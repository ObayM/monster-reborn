#include "../decomp.h"

GAME_FN(0x574f40, CDECLCALL, uint32_t, sub_574f40, (uint16_t *p, uint32_t a, uint32_t b, uint32_t c)) {
    return CALL_CDECL(0x574f70, a, b, c, (uint32_t)*p);
}
