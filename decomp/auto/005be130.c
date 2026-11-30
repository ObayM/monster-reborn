#include "../decomp.h"

/* reads a 16-bit global value */
GAME_FN(0x5be130, CDECLCALL, uint16_t, sub_5be130, (void)) {
    return GAME_VAR(uint16_t, 0x5efbc8);
}
