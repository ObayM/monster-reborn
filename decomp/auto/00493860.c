#include "../decomp.h"

/* destructor-style teardown of an object whose `this` points 4 bytes into the allocation */
GAME_FN(0x493860, THISCALL, uint32_t, WinApp_Destruct, (uint32_t *self)) {
    uint32_t base = (uint32_t)self;
    FIELD(uint32_t, self, -4) = ADDR(WinApp_Vtable);
    FIELD(uint32_t, self, 0) = ADDR(WinApp_ThreadVtable);
    CALL_THIS(GAME_VAR(uint32_t, 0x5dc094), self);
    CALL(WinApp_CountDown);
    CALL(Window_Destroy, (uint8_t *)self + 0x10);
    return CALL(Thread_Destroy, ((base - 4) != 0) ? base : 0);
}
