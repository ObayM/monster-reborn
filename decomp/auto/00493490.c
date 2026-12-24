#include "../decomp.h"

/* vtordisp this-adjustment thunk: ECX -= [ECX-4], then tail-jumps to the method at 0x4934a0 */
GAME_FN(0x493490, THISCALL, uint32_t, sub_493490, (uint32_t self)) {
    uint32_t adj = self - *(uint32_t *)(uintptr_t)(self - 4);
    return CALL_THIS(0x4934a0, adj);
}
