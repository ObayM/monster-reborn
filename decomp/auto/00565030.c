#include "../decomp.h"

/* Same as Thread_Main, but on the caller's thread. */
GAME_FN(0x565030, THISCALL, uint32_t, Thread_RunHere, (void *self)) {
    void **vtbl = *(void ***)self;
    CALL_THIS(vtbl[9], self);
    vtbl = *(void ***)self;
    CALL_THIS(vtbl[0], self);
    vtbl = *(void ***)self;
    CALL_THIS(vtbl[10], self);
    return 0;
}
