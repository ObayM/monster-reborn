#include "../decomp.h"

/* adjustor thunk that shifts this by the displacement at [this-4], then jumps to 0x492300 */
GAME_FN(0x4922f0, THISCALL, uint32_t, sub_4922f0, (uint8_t *self)) {
    uint32_t adjusted = (uint32_t)self - *(uint32_t *)(self - 4);
    return CALL_THIS(0x492300, (void *)adjusted);
}
