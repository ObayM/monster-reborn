#include "../decomp.h"

/* returns the low byte of a global state word */
GAME_FN(0x5a9050, CDECLCALL, uint32_t, sub_5a9050, (void)) {
    return GAME_VAR(uint32_t, 0xa55d3c) & 0xff;
}
