#include "../decomp.h"

/* copies three global values into another set of globals */
GAME_FN(0x5b88a0, CDECLCALL, void, sub_5b88a0_5b88a0, (void)) {
    uint32_t a = GAME_VAR(uint32_t, 0xa5504c);
    uint32_t b = GAME_VAR(uint32_t, 0xa55044);
    uint32_t c = GAME_VAR(uint32_t, 0xa55048);
    GAME_VAR(uint32_t, 0xa55064) = a;
    GAME_VAR(uint32_t, 0xa5505c) = b;
    GAME_VAR(uint32_t, 0xa55060) = c;
}
