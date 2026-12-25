#include "../decomp.h"

/* scalar deleting destructor: installs vtable, optionally frees the object */
GAME_FN(0x5495f0, THISCALL, uint32_t *, AssetListTag_Delete, (uint32_t *self, uint8_t flags)) {
    self[0] = ADDR(AssetListTag_Vtable);
    if (flags & 1) {
        CALL(Mem_Free, (uint32_t)self);
    }
    return self;
}
