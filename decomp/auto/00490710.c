#include "../decomp.h"

/* scalar deleting destructor: resets the vtable and frees the object when asked */
GAME_FN(0x490710, THISCALL, uint32_t *, AudioReaderFactory_Delete, (uint32_t *self, uint32_t flags)) {
    *self = ADDR(AudioReaderFactory_Vtable);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}
