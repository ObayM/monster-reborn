#include "../decomp.h"

/* adjusts this by the vtordisp word at -4 and tail-jumps to the real virtual method */
GAME_FN(0x4926d0, THISCALL, uint32_t, VtordispThunk_4926d0, (uint8_t *self, uint32_t arg)) {
    uint8_t *adjusted = self - *(int32_t *)(self - 4);
    guest_shift(8);   /* a jmp */
    return CALL_THIS(0x4926e0, adjusted, arg);
}
