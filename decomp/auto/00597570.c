#include "../decomp.h"

/* dispatches to one of two handlers based on a configuration bit indexed by a flag in the object */
GAME_FN(0x597570, CDECLCALL, uint32_t, sub_597570, (void *obj, uint32_t arg)) {
    uint32_t selector = (((uint32_t)GAME_VAR(uint8_t, 0xa54e5c) >> 1) & 3);
    uint32_t bit = ((uint8_t *)obj)[2] & 1;

    if ((selector >> bit) & 1) {
        return CALL_CDECL(0x5b3fa0, obj, arg, 0x1d4);
    }
    return CALL_CDECL(0x593440, obj, arg);
}
