#include "../decomp.h"

/* query whether table entry for index has bit 3 set; wide mode delegates to helper */
GAME_FN(0x5c42f5, CDECLCALL, uint32_t, Flags_HasBit8, (uint32_t index)) {
    if (Locale_MaxCharBytes > 1) {
        return CALL(Char_GetTypeMask, index, 8);
    }
    return (uint32_t)((uint8_t *)Ctype_Table)[index * 2] & 8;
}
