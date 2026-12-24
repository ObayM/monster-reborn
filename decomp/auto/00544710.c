#include "../decomp.h"

/* runs EnumWindows with callback at 0x544730, returning non-zero if it succeeded */
GAME_FN(0x544710, CDECLCALL, int32_t, sub_544710, (uint32_t lParam)) {
    uint32_t ok = CALL_STD(GAME_VAR(uint32_t, 0x5da2a0), 0x544730, lParam);
    return ok != 0;
}
