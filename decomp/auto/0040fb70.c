#include "../decomp.h"

GAME_FN(0x40fb70, THISCALL, uint32_t, MainWindow_Destruct, (uint32_t *self))
{
    *self = ADDR(MainWindow_Vtable);
    return CALL(WindowHandlers_RemoveForCurrentThread, self);
}
