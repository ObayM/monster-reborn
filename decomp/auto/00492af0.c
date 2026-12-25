#include "../decomp.h"

/* virtual-base delete thunk: steps back to the whole WavFile, destroys it and frees it when bit 0 of the flags asks for it */
GAME_FN(0x492af0, THISCALL, uint32_t, WavFile_DeleteThunk, (uint32_t self, uint32_t flags)) {
    uint32_t vbase = self - *(uint32_t *)(uintptr_t)(self - 4);
    uint32_t wav = vbase - 0x54;

    CALL(WavFile_Destruct, vbase);
    *(uint32_t *)(uintptr_t)vbase = ADDR(WavFile_BaseVtable);
    if (flags & 1) {
        CALL(Mem_Free, wav);
    }
    return wav;
}
