#include "../decomp.h"

/* true when the character is a lowercase letter */
GAME_FN(0x5c42cd, CDECLCALL, uint32_t, Ctype_IsLower, (uint32_t ch)) {
    if (Locale_MaxCharBytes > 1) {
        return CALL(Char_GetTypeMask, ch, 2);
    }
    return GAME_VAR(uint8_t *, ADDR(Ctype_Table))[ch * 2] & 2;
}
