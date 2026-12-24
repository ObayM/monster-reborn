#include "../decomp.h"

/* query whether table entry for index has bit 3 set; wide mode delegates to helper */
GAME_FN(0x5c42f5, CDECLCALL, uint32_t, Flags_HasBit8_5c42f5, (uint32_t index)) {
    if (GAME_VAR(int32_t, 0x5f11f4) > 1) {
        return CALL_CDECL(0x5c7b09, index, 8);
    }
    return (uint32_t)((uint8_t *)GAME_VAR(uint32_t, 0x5f0fe8))[index * 2] & 8;
}
