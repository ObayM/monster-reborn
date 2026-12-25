#include "../decomp.h"

GAME_FN(0x564fa0, THISCALL, uint32_t, Thread_Destroy, (uint32_t *self)) {
    *self = ADDR(Thread_Vtable);
    return CALL(Thread_Join, self);
}
