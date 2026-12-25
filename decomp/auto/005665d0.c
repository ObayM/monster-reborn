#include "../decomp.h"

/* constructor: sets up a derived object with a circular list header */
GAME_FN(0x5665d0, THISCALL, uint32_t *, sub_5665d0, (uint32_t *self)) {
    uint8_t u = 0;   /* the original copies an uninitialized stack byte (an empty std::allocator) */
    uint8_t *base = (uint8_t *)self;
    uint8_t *sub = base + 0x3c;
    uint32_t *node;

    FIELD(uint32_t, base, 0x00) = 0x5da5fc;
    FIELD(uint8_t, base, 0x10) = u;
    FIELD(uint32_t, base, 0x14) = 0;
    FIELD(uint32_t, base, 0x18) = 0;
    FIELD(uint32_t, base, 0x1c) = 0;
    FIELD(uint8_t, base, 0x20) = u;
    FIELD(uint32_t, base, 0x24) = 0;
    FIELD(uint32_t, base, 0x28) = 0;
    FIELD(uint32_t, base, 0x2c) = 0;
    FIELD(uint32_t, base, 0x38) = 0x10ca0000;
    FIELD(uint8_t, sub, 0) = u;
    node = (uint32_t *)CALL(new_54a1d0, 0xc);
    node[0] = (uint32_t)node;
    node[1] = (uint32_t)node;
    FIELD(uint32_t, sub, 4) = (uint32_t)node;
    FIELD(uint32_t, sub, 8) = 0;
    CALL(Object_Ctor_496610, sub + 0xc);
    FIELD(uint32_t, base, 0x00) = 0x5dcdfc;
    FIELD(uint32_t, base, 0x04) = 0;
    FIELD(uint32_t, base, 0x08) = 0;
    FIELD(uint8_t, base, 0x64) = 1;
    FIELD(uint8_t, base, 0x65) = 0;
    FIELD(uint8_t, base, 0x66) = 0;
    FIELD(uint8_t, base, 0x6c) = 0;
    FIELD(uint8_t, base, 0x67) = 0;
    FIELD(uint32_t, base, 0x68) = 0;
    return self;
}
