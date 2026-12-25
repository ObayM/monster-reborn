#include "../decomp.h"

/* queries a flag for an index: fast lookup table normally, else calls a slower helper */
GAME_FN(0x5c42cd, CDECLCALL, uint32_t, Ctype_IsLower, (uint32_t param)) {
    if (Locale_MaxCharBytes > 1) {
        return CALL(Char_GetTypeMask, param, 2);
    }
    return ((uint8_t *)Ctype_Table)[param * 2] & 2;
}
