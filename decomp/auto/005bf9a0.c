#include "../decomp.h"

/* stores two global values used by the game */
GAME_FN(0x5bf9a0, CDECLCALL, void, SetGlobalPair_5bf9a0, (uint32_t a, uint32_t b)) {
    GAME_VAR(uint32_t, 0xa53770) = a;
    GAME_VAR(uint32_t, 0xa53758) = b;
}
