#include "../decomp.h"

/* sets the object's vtable pointer to ThreadObject_Vtable, then calls a base/cleanup function with the object */
GAME_FN(0x493f70, THISCALL, uint32_t, ThreadObject_Destruct, (uint32_t *self)) {
    *self = STR(0x5dc0e0, "P?I");
    return CALL(ThreadTable_ClearThreadObject, self);
}
