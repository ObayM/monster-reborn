#include "../decomp.h"

/* adjusts an embedded-object pointer back to its owning object, then tail-calls the method at 0x490d60 */
GAME_FN(0x490d50, THISCALL, uint32_t, sub_490d50, (uint32_t self)) {
    uint32_t owner = self - *(uint32_t *)(self - 4);
    guest_shift(4);   /* a jmp */
    return CALL_THIS(0x490d60, owner);
}
