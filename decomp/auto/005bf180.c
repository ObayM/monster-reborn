#include "../decomp.h"

/* returns whether bit 0 or bit 9 of a global flags word is set */
GAME_FN(0x5bf180, CDECLCALL, uint32_t, Flags_TestBit0or9_5bf180, (void)) {
    uint32_t v = GAME_VAR(uint32_t, 0xa54e54) & 0x201;
    return v != 0;
}
