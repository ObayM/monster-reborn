#include "../decomp.h"

/* looks up and sets up two objects for this, then calls a virtual method on the sub-object at this+0x10 under a critical section */
GAME_FN(0x4901e0, THISCALL, uint32_t, Music_CreateBuffers, (uint8_t *self)) {
    uint32_t *obj1 = (uint32_t *)CALL(StreamBuffer_Create, FIELD(uint32_t, self, 0x48), FIELD(uint32_t, self, 0x30));
    FIELD(uint32_t *, self, 0x50) = obj1;
    if (obj1 == NULL) {
        return 1;
    }
    uint32_t *obj2 = (uint32_t *)CALL_THIS(((uint32_t *)*obj1)[2], obj1, FIELD(uint32_t, self, 0x4c));
    FIELD(uint32_t *, self, 0x54) = obj2;
    if (obj2 == NULL) {
        return 2;
    }
    CALL_STD(((uint32_t *)*obj2)[1], obj2);
    uint32_t arg = FIELD(uint32_t, self, 0x44);
    CALL(Lockable_Enter, (uint8_t *)0x5f3458);
    uint8_t *base = (uint8_t *)FIELD(uint32_t, FIELD(uint8_t *, self, 0x10), 4);
    uint8_t *sub = base + (uint32_t)self + 0x10;
    CALL_THIS(((uint32_t *)*(uint32_t *)sub)[8], sub, arg);
    CALL(Lockable_Leave, 0x5f3458);
    FIELD(uint8_t, self, 0x14) = 0;
    return 0;
}
