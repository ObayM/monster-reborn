#include "../decomp.h"

/* adjusts this by the vtordisp word at -4 and tail-jumps to the real virtual method */
GAME_FN(0x4926d0, THISCALL, uint32_t, WavFile_OpenThunk, (uint8_t *self, const char *name)) {
    uint8_t *adjusted = self - *(int32_t *)(self - 4);
    guest_shift(8);   /* a jmp */
    return CALL(WavFile_Open, adjusted, name);
}
