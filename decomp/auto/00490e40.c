#include "../decomp.h"

/* adjustor thunk: applies the object offset at [this-4] and a fixed -0x6c bias, then tail-forwards one stack argument */
GAME_FN(0x490e40, THISCALL, uint32_t, AdjustorThunk_490e40, (uint8_t *self, uint32_t arg)) {
    uint32_t delta = *(uint32_t *)(self - 4);
    uint8_t *adjusted = (uint8_t *)((uint32_t)self - delta - 0x6c);
    return CALL_THIS(0x490760, adjusted, arg);
}
