#include "../decomp.h"

/* adjusts this by the vtordisp word at -4 and tail-jumps to the real virtual method (which pops 1 stack arg) */
GAME_FN(0x4926d0, THISCALL, uint32_t, VtordispThunk_4926d0, (uint8_t *self, uint32_t arg)) {
    uint32_t adjusted = (uint32_t)self - *(uint32_t *)(self - 4);
    return CALL_THIS(0x4926e0, adjusted, arg);
}
