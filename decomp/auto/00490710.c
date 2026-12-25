#include "../decomp.h"

/* sets this object's vtable and optionally frees it */
GAME_FN(0x490710, THISCALL, uint32_t *, AudioReaderFactory_Delete, (uint32_t *self, uint32_t flags)) {
    *self = ADDR(AudioReaderFactory_Vtable);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}
