#include "../decomp.h"

/* constructor: installs the vtable and runs the base initializer */
GAME_FN(0x493f30, THISCALL, void *, Object_Init_493f30, (void *self))
{
    *(uint32_t *)self = STR(0x5dc0e0, "P?I");
    CALL(ThreadTable_SetCurrentThreadValue, self);
    return self;
}
