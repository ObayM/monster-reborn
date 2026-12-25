#include "../decomp.h"

/* true when the character is a control character */
GAME_FN(0x5c431d, CDECLCALL, uint32_t, Ctype_IsControl, (uint32_t ch)) {
    if (Locale_MaxCharBytes > 1) {
        return CALL(Char_GetTypeMask, ch, 0x20);
    }
    return GAME_VAR(uint8_t *, ADDR(Ctype_Table))[ch * 2] & 0x20;
}
