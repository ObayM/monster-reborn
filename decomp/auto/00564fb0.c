#include "../decomp.h"

GAME_FN(0x564fb0, THISCALL, uint32_t, Thread_Start, (void *self)) {
    void **vtbl = *(void ***)self;
    CALL_THIS(vtbl[2], self);
    FIELD(uint32_t, self, 8) = CALL(Thread_Begin, AT_Thread_Main, 0, self);
    return FIELD(uint32_t, self, 8) == 0xffffffff;
}
