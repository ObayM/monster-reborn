#include "../decomp.h"

/* starts the thread and returns 1 when it could not be created */
GAME_FN(0x564fb0, THISCALL, uint32_t, Thread_Start, (void *self)) {
    void **vtbl = *(void ***)self;
    CALL_THIS(vtbl[2], self);
    uint32_t handle = CALL(Thread_Begin, AT_Thread_Main, 0, self);
    FIELD(uint32_t, self, 8) = handle;
    return handle == 0xffffffff;
}
