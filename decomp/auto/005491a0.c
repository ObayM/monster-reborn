#include "../decomp.h"

/* constructor: base init, set vtable, register this with two global objects if present */
GAME_FN(0x5491a0, THISCALL, void *, sub_5491a0, (void *self)) {
    CALL(sub_549010, self);
    FIELD(uint32_t, self, 0) = 0x5dc9cc;
    uint32_t a = CALL(ThreadTable_FindCurrent_494470);
    if (a != 0) {
        CALL(List_PushBack_5493a0, a + 0x1c8, self);
    }
    uint32_t b = CALL(ThreadTable_FindCurrent_494620);
    if (b != 0) {
        CALL(List_PushBack_5493a0, b + 0x48, self);
    }
    return self;
}
