#include "../decomp.h"

GAME_FN(0x40fb80, THISCALL, void *, MainWindow_Delete, (void *self, uint32_t param_2)) {
    *(uint32_t *)self = ADDR(MainWindow_Vtable);
    CALL(WindowHandlers_RemoveForCurrentThread, self);
    if (((uint8_t)param_2 & 1) != 0) {
        CALL(Mem_Free, self);
    }
    return self;
}
