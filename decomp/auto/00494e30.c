#include "../decomp.h"

/* tail-jumps to vtable slot 0x1c of the object stored at self+8 */
GAME_FN(0x494e30, THISCALL, uint32_t, MusicPlayer_GetVolume, (uint8_t *self)) {
    void *obj = (void *)(uintptr_t)FIELD(uint32_t, self, 0x8);
    uint32_t vtbl = FIELD(uint32_t, obj, 0);
    uint32_t fn = FIELD(uint32_t, (void *)(uintptr_t)vtbl, 0x1c);
    return CALL_THIS(fn, obj);
}
