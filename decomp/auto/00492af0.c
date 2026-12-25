#include "../decomp.h"

GAME_FN(0x492af0, THISCALL, uint32_t, WavFile_DeleteThunk, (uint32_t self, uint32_t param)) {
    uint32_t base = self - *(uint32_t *)(uintptr_t)(self - 4);
    uint32_t obj = base - 0x54;

    CALL(WavFile_Destruct, base);
    *(uint32_t *)(uintptr_t)base = ADDR(WavFile_BaseVtable);
    if ((param & 0xff) & 1) {
        CALL(Mem_Free, obj);
    }
    return obj;
}
