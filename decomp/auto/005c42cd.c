#include "../decomp.h"

/* queries a flag for an index: fast lookup table normally, else calls a slower helper */
GAME_FN(0x5c42cd, CDECLCALL, uint32_t, sub_5c42cd, (uint32_t param)) {
    if (GAME_VAR(int32_t, 0x5f11f4) > 1) {
        return CALL(Char_GetTypeMask, param, 2);
    }
    return ((uint8_t *)GAME_VAR(uint32_t, 0x5f0fe8))[param * 2] & 2;
}
