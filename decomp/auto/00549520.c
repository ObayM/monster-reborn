#include "../decomp.h"

/* initializes an object's embedded members and allocates its fourth embedded helper */
GAME_FN(0x549520, THISCALL, uint32_t *, sub_549520, (uint32_t *self)) {
    uint32_t alloc;

    FIELD(uint32_t, self, 0x0c) = 0x5dc0e8;
    FIELD(uint32_t, self, 0x10) = 0;
    FIELD(uint8_t,  self, 0x14) = 0;

    FIELD(uint32_t, self, 0x18) = 0x5dbd20;
    FIELD(uint32_t, self, 0x1c) = 0;
    FIELD(uint8_t,  self, 0x20) = 0;

    FIELD(uint32_t, self, 0x24) = 0x5dbd20;
    FIELD(uint32_t, self, 0x28) = 0;
    FIELD(uint8_t,  self, 0x2c) = 0;

    FIELD(uint32_t, self, 0x30) = 0x5dca4c;
    FIELD(uint32_t, self, 0x34) = 0;
    FIELD(uint8_t,  self, 0x38) = 0;

    FIELD(uint32_t, self, 0x3c) = 0x5dca48;
    FIELD(uint32_t, self, 0x40) = 0;
    FIELD(uint8_t,  self, 0x44) = 0;

    FIELD(uint32_t, self, 0x4c) = 0x5da558;
    FIELD(uint32_t, self, 0x50) = 0;
    FIELD(uint32_t, self, 0x54) = 0;
    FIELD(uint32_t, self, 0x58) = 0;

    FIELD(uint32_t, self, 0x00) = 0x5dc9fc;
    FIELD(uint32_t, self, 0x04) = 0;
    FIELD(uint8_t,  self, 0x48) = 1;

    alloc = CALL_CDECL(0x54a1d0, 4);
    if (alloc != 0) {
        FIELD(uint32_t, (void *)alloc, 0) = 0x5dc9f4;
    }

    {
        uint32_t vtable = FIELD(uint32_t, self, 0x4c);
        uint32_t method = FIELD(uint32_t, (void *)vtable, 4);
        CALL_THIS(method, (uint8_t *)self + 0x4c);
    }

    if (alloc != 0) {
        FIELD(uint32_t, self, 0x50) = alloc;
        FIELD(uint32_t, self, 0x58) = (uint32_t)(self + 0x13);
        FIELD(uint32_t, self, 0x54) = (uint32_t)(self + 0x13);
    }

    return self;
}
