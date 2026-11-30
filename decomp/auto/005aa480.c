#include "../decomp.h"

/* refreshes some state then returns two flag bits from a global */
GAME_FN(0x5aa480, CDECLCALL, uint32_t, sub_5aa480, (void)) {
    CALL_CDECL(0x4182d0);
    return GAME_VAR(uint32_t, 0xa54e54) & 0x201;
}
