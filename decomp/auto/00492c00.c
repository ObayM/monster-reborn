#include "../decomp.h"

/* adjusts this by subtracting the value at [this-4], then tail-calls 0x492c10 */
GAME_FN(0x492c00, THISCALL, uint32_t, Thunk_AdjustThis_492c00, (uint32_t self)) {
    uint32_t offset = *(uint32_t *)(uintptr_t)(self - 4);
    return CALL_THIS(0x492c10, self - offset);
}
