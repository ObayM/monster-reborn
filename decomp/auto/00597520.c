#include "../decomp.h"

/* dispatches to one of two implementations based on a global mode flag and bit 0 of the byte at obj+2 */
GAME_FN(0x597520, CDECLCALL, uint32_t, sub_597520, (uint32_t obj, uint32_t arg)) {
    uint32_t sel = ((uint32_t)GAME_VAR(uint8_t, 0xa54e5c) >> 1) & 3;
    uint32_t bit = (*(uint8_t *)(uintptr_t)(obj + 2)) & 1;
    if ((sel >> bit) & 1) {
        return CALL_CDECL(0x5b3fa0, obj, arg, 0x5f9);
    }
    return CALL_CDECL(0x593440, obj, arg);
}
