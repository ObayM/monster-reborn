#include "../decomp.h"

/* the vtable entry for Open: undoes the vtordisp displacement and tail-calls DShowReader_Open, preserving EDX */
GAME_FN(0x491d80, FASTCALL, uint32_t, DShowReader_OpenThunk, (uint32_t self, uint32_t edx, uint32_t arg)) {
    uint32_t disp = *(uint32_t *)(uintptr_t)(self - 4);
    return CALL_FAST(AT_DShowReader_Open, self - disp, edx, arg);
}
