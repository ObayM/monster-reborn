#include "../decomp.h"

/* runs three virtual calls on the object in sequence (slots +0x24, +0x00, +0x28), reloading the vtable each time */
GAME_FN(0x565030, THISCALL, uint32_t, sub_565030, (void *self)) {
    void **vt = *(void ***)self;
    CALL_THIS(vt[0x24 / 4], self);
    vt = *(void ***)self;
    CALL_THIS(vt[0], self);
    vt = *(void ***)self;
    CALL_THIS(vt[0x28 / 4], self);
    return 0;
}
