#include "../decomp.h"

/* checks a flag bit for a value and clears bit 0x20 then subtracts 7 if absent */
GAME_FN(0x5cc58c, CDECLCALL, uint32_t, HexDigit_Adjust, (uint32_t param)) {
    uint32_t result;

    if (Locale_MaxCharBytes > 1) {
        result = CALL(Char_GetTypeMask, param, 4);
    } else {
        uint8_t *table = GAME_VAR(uint8_t *, ADDR(Ctype_Table));
        result = table[param * 2] & 4;
    }

    if (result == 0) {
        param = (param & 0xffffffdfu) - 7;
    }

    return param;
}
