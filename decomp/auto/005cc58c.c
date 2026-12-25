#include "../decomp.h"

/* clears bit 0x20 and subtracts 7 unless the character is a hex digit */
GAME_FN(0x5cc58c, CDECLCALL, uint32_t, HexDigit_Adjust, (uint32_t ch)) {
    uint32_t flags;
    if (Locale_MaxCharBytes > 1)
        flags = CALL(Char_GetTypeMask, ch, 4);
    else
        flags = GAME_VAR(uint8_t *, ADDR(Ctype_Table))[ch * 2] & 4;

    if (flags == 0)
        ch = (ch & 0xffffffdf) - 7;
    return ch;
}
