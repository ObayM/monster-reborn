#include "../decomp.h"

/* checks a flag and stored value, then calls the handler and returns 0x7f */
GAME_FN(0x584c80, CDECLCALL, uint32_t, sub_584c80_584c80, (uint8_t *p1)) {
    uint32_t ret;

    if ((p1[4] & 0x04) != 0)
        return ((uint32_t)(uintptr_t)p1) & 0xFFFF0000u;

    if (GAME_VAR(uint8_t, 0xa55c8a) != 0x80)
        return ((uint32_t)(uintptr_t)p1) & 0xFFFF0000u;

    ret = CALL_CDECL(0x576940, p1, 0x1f001f);
    return (ret & 0xFFFF0000u) | 0x7f;
}
