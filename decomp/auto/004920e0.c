#include "../decomp.h"

/* tail-jumps to vtable slot 0x20 of the object stored at self+0xc */
GAME_FN(0x4920e0, THISCALL, uint32_t, PcmReader_GetDataSize, (uint8_t *self)) {
    void *obj = (void *)(uintptr_t)FIELD(uint32_t, self, 0xc);
    uint32_t vtbl = FIELD(uint32_t, obj, 0);
    uint32_t fn = FIELD(uint32_t, (void *)(uintptr_t)vtbl, 0x20);
    guest_shift(4);   /* a jmp */
    return CALL_THIS(fn, obj);
}
