#include "../decomp.h"

GAME_FN(0x40fb80, THISCALL, void *, MainWindow_Delete, (void *self, uint32_t flags))
{
    *(uint32_t *)self = ADDR(MainWindow_Vtable);
    CALL(WindowHandlers_RemoveForCurrentThread, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}
