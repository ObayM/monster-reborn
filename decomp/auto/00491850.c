#include "../decomp.h"

/* adjusts this by the vtordisp at [this-4], then tail-calls Byte_Exchange (which only sets AL) */
GAME_FN(0x491850, THISCALL, uint8_t, VtordispThunk_491850, (uint8_t *self, uint32_t arg)) {
    uint32_t adjusted = (uint32_t)self - *(uint32_t *)(self - 4);
    return (uint8_t)CALL(Byte_Exchange, (void *)adjusted, arg);
}
