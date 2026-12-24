#include "../decomp.h"

/* advances the pointer by 8 and returns the first dword of the consumed 8-byte entry */
GAME_FN(0x5c8482, CDECLCALL, uint32_t, sub_5c8482, (uint32_t *p)) {
    uint32_t old = *p;
    *p = old + 8;
    return *(uint32_t *)old;
}
