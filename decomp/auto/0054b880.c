#include "../decomp.h"

/* tail-jumps to vtable slot 0x5c of the object stored at self+8 */
GAME_FN(0x54b880, THISCALL, uint32_t, MovieRef_GetCenterFlag, (uint8_t *self)) {
    void *obj = (void *)(uintptr_t)FIELD(uint32_t, self, 0x8);
    uint32_t vtbl = FIELD(uint32_t, obj, 0);
    uint32_t fn = FIELD(uint32_t, (void *)(uintptr_t)vtbl, 0x5c);
    guest_shift(4);   /* a jmp */
    return CALL_THIS(fn, obj);
}
