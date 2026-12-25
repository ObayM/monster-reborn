#include "../decomp.h"

/* Same as Thread_Main, but on the caller's thread. */
GAME_FN(0x565030, THISCALL, uint32_t, Thread_RunHere, (void *self)) {
    void **vt = *(void ***)self;
    CALL_THIS(vt[0x24 / 4], self);
    vt = *(void ***)self;
    CALL_THIS(vt[0], self);
    vt = *(void ***)self;
    CALL_THIS(vt[0x28 / 4], self);
    return 0;
}
