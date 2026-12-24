#include "../decomp.h"

/* adjusts this by the vtordisp at [this-4], then tail-calls 0x4923b0 (which only sets AL) */
GAME_FN(0x491850, THISCALL, uint8_t, VtordispThunk_491850, (uint8_t *self, uint32_t arg)) {
    uint32_t adjusted = (uint32_t)self - *(uint32_t *)(self - 4);
    return (uint8_t)CALL_THIS(0x4923b0, (void *)adjusted, arg);
}
