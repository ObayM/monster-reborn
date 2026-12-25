#include "../decomp.h"

GAME_FN(0x574f40, CDECLCALL, uint32_t, Place_TurnOverBy, (uint16_t *p, uint32_t a, uint32_t b, uint32_t c)) {
    return CALL(Place_TurnOver, a, b, c, (uint32_t)*p);
}
