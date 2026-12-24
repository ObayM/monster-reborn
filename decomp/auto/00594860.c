#include "../decomp.h"

/* conditionally dispatches to one of two handlers based on a global flag byte */
GAME_FN(0x594860, CDECLCALL, uint32_t, sub_594860, (uint32_t obj, uint32_t arg)) {
    uint32_t g = GAME_VAR(uint8_t, 0xa54e5c);
    uint32_t flag = (g >> 1) & 3;
    uint32_t bit = *(uint8_t *)(obj + 2) & 1;

    if ((flag >> (bit & 31)) & 1) {
        return CALL_CDECL(0x5b3fa0, obj, arg, 0x4de);
    }
    return CALL_CDECL(0x593440, obj, arg);
}
