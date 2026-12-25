#include "../decomp.h"

/* Registers itself as this thread's current object. */
GAME_FN(0x493f30, THISCALL, void *, ThreadObject_Construct, (void *self))
{
    *(uint32_t *)self = STR(0x5dc0e0, "P?I");
    CALL(ThreadTable_SetThreadObject, self);
    return self;
}
