#include "../decomp.h"

/* returns 1 if the given address is a valid code pointer, 0 otherwise */
GAME_FN(0x5ccde4, CDECLCALL, uint32_t, IsValidCodePointer_5ccde4, (uint32_t fnptr)) {
    uint32_t result = 1;
    if (CALL_STD(GAME_VAR(uint32_t, 0x5da0b4), fnptr) != 0) {
        result = 0;
    }
    return result;
}
