#include "../decomp.h"

/* adjusts `this` by the 32-bit offset stored at [this-4] and tail-calls AcmReader_Open with its stack argument */
GAME_FN(0x491750, THISCALL, uint32_t, AcmReader_OpenThunk, (uint8_t *self, uint32_t arg)) {
    uint32_t offset = *(uint32_t *)(self - 4);
    uint8_t *adjusted = (uint8_t *)((uintptr_t)self - offset);
    return CALL(AcmReader_Open, adjusted, arg);
}
