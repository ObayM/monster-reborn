#include "../decomp.h"

/* adjusts an embedded-object pointer back to its owning object, then tail-calls the method at 0x490bf0 */
GAME_FN(0x490be0, THISCALL, uint32_t, sub_490be0, (uint32_t self)) {
    uint32_t owner = self - *(uint32_t *)(self - 4);
    return CALL_THIS(0x490bf0, owner);
}
