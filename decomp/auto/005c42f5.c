#include "../decomp.h"

/* tests bit 8 of the character's type entry */
GAME_FN(0x5c42f5, CDECLCALL, uint32_t, Flags_HasBit8, (uint32_t ch)) {
    if (Locale_MaxCharBytes > 1) {
        return CALL(Char_GetTypeMask, ch, 8);
    }
    return GAME_VAR(uint8_t *, ADDR(Ctype_Table))[ch * 2] & 8;
}
