#include "../decomp.h"

/* Checks a global flag, then passes a caller stack slot through two cdecl helpers. */
GAME_FN(0x5c0430, CDECLCALL, uint32_t, sub_5c0430, (uint32_t arg)) {
    if (GAME_VAR(uint8_t, 0xa53878) == 0) {
        return 0;
    }
    CALL_CDECL(0x5c1530, &arg);
    CALL_CDECL(0x5c0910, &arg);
    return 1;
}
