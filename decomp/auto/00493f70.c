#include "../decomp.h"

/* sets the object's vtable pointer to ThreadObject_Vtable, then calls a base/cleanup function with the object */
GAME_FN(0x493f70, THISCALL, uint32_t, ThreadObject_Destruct, (uint32_t *self)) {
    *self = ADDR(ThreadObject_Vtable);
    return CALL(ThreadTable_ClearThreadObject, self);
}
