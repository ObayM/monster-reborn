#include "../decomp.h"

/* Adjusts the object pointer, resets vtables, invokes a virtual method, and optionally frees the object */
GAME_FN(0x4934d0, THISCALL, uint32_t, Mp3File_Delete, (uint32_t self, uint32_t param_2)) {
    uint32_t ecx = self - *(uint32_t *)(self - 4);
    uint32_t esi = ecx - 0x3c;
    uint32_t vbptr, offset, obj, vftbl, fn;

    vbptr = *(uint32_t *)esi;
    offset = *(uint32_t *)(vbptr + 4);
    *(uint32_t *)(esi + offset) = ADDR(Mp3File_Vtable);

    vbptr = *(uint32_t *)esi;
    offset = *(uint32_t *)(vbptr + 4);
    *(uint32_t *)(esi + offset - 4) = offset - 0x3c;

    vbptr = *(uint32_t *)esi;
    offset = *(uint32_t *)(vbptr + 4);
    obj = esi + offset;
    vftbl = *(uint32_t *)obj;
    fn = *(uint32_t *)vftbl;
    CALL_THIS(fn, obj);

    *(uint32_t *)(esi + 0x3c) = ADDR(WavFile_BaseVtable);
    if ((param_2 & 1) != 0) {
        CALL(Mem_Free, esi);
    }
    return esi;
}
