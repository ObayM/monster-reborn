#include "../decomp.h"

/* initializes an object's vtable and registers it with the current thread's two lists */
GAME_FN(0x5490a0, THISCALL, uint32_t *, Object_Init_5490a0, (uint32_t *self)) {
    CALL(sub_549010, self);
    self[0] = 0x5dc9b8;

    uint32_t v = CALL(ThreadTable_FindCurrent_494470);
    if (v != 0) {
        CALL(List_PushBack_5493a0, (uint32_t *)(v + 0x1bc), self);
    }

    v = CALL(ThreadTable_FindCurrent_494620);
    if (v != 0) {
        CALL(List_PushBack_5493a0, (uint32_t *)(v + 0x3c), self);
    }

    return self;
}
