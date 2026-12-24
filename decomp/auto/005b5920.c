#include "../decomp.h"

GAME_FN(0x5b5920, CDECLCALL, int32_t, sub_5b5920, (uint8_t *p)) {
    uint32_t arg = 1 - ((uint32_t)p[2] & 1);
    int32_t r = (int32_t)CALL_CDECL(0x5b0420, arg);
    return r >= 0;
}
