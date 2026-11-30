#include "../decomp.h"

/* returns the value of a global */
GAME_FN(0x5c09f0, CDECLCALL, uint32_t, GetGlobal_a53880_5c09f0, (void)) {
    return GAME_VAR(uint32_t, 0xa53880);
}
