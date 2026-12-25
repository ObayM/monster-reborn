#include "../decomp.h"

/* calls virtual method at vtable+8, then starts a thread-like worker via Thread_Begin (beginthread-style) and returns whether it failed */
GAME_FN(0x564fb0, THISCALL, uint32_t, sub_564fb0, (void *self)) {
    void **vtbl = *(void ***)self;
    CALL_THIS(vtbl[2], self);
    FIELD(uint32_t, self, 8) = CALL(Thread_Begin, 0x565050, 0, self);
    return FIELD(uint32_t, self, 8) == 0xffffffff;
}
