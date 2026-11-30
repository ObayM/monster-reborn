#include "../decomp.h"

/* destructor: resets vtables and releases the owned buffers and shared ref in reverse order */
GAME_FN(0x549630, THISCALL, void, sub_549630_549630, (uint8_t *self)) {
    uint8_t *ref = self + 0x4c;
    FIELD(uint32_t, self, 0x0) = 0x5dc9fc;
    CALL_THIS(0x549780, self);
    FIELD(uint32_t, ref, 0x0) = 0x5da558;
    if (FIELD(uint32_t, ref, 0x8) != 0) {
        if (FIELD(uint32_t, ref, 0x8) == (uint32_t)ref) {
            uint32_t obj = FIELD(uint32_t, ref, 0x4);
            if (obj != 0) {
                CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, obj, 0), 4), obj, 1);
            }
        } else {
            FIELD(uint32_t, FIELD(uint32_t, ref, 0x8), 0xc) = FIELD(uint32_t, ref, 0xc);
            FIELD(uint32_t, FIELD(uint32_t, ref, 0xc), 0x8) = FIELD(uint32_t, ref, 0x8);
        }
        FIELD(uint32_t, ref, 0xc) = 0;
        FIELD(uint32_t, ref, 0x8) = 0;
    }
    FIELD(uint32_t, ref, 0x4) = 0;
    FIELD(uint32_t, ref, 0x0) = 0x5da448;

    {
        uint32_t p = FIELD(uint32_t, self, 0x40);
        FIELD(uint32_t, self, 0x3c) = 0x5dca48;
        if (p != 0 && FIELD(uint8_t, self, 0x44) != 0) {
            CALL_THIS(0x549eb0, p, 3);
            FIELD(uint8_t, self, 0x44) = 0;
        }
        FIELD(uint32_t, self, 0x40) = 0;
    }
    {
        uint32_t p = FIELD(uint32_t, self, 0x34);
        FIELD(uint32_t, self, 0x30) = 0x5dca4c;
        if (p != 0 && FIELD(uint8_t, self, 0x38) != 0) {
            CALL_CDECL(0x54a2d0, p);
            FIELD(uint8_t, self, 0x38) = 0;
        }
        FIELD(uint32_t, self, 0x34) = 0;
    }
    {
        uint32_t p = FIELD(uint32_t, self, 0x28);
        FIELD(uint32_t, self, 0x24) = 0x5dbd20;
        if (p != 0 && FIELD(uint8_t, self, 0x2c) != 0) {
            CALL_CDECL(0x54a2d0, p);
            FIELD(uint8_t, self, 0x2c) = 0;
        }
        FIELD(uint32_t, self, 0x28) = 0;
    }
    {
        uint32_t p = FIELD(uint32_t, self, 0x1c);
        FIELD(uint32_t, self, 0x18) = 0x5dbd20;
        if (p != 0 && FIELD(uint8_t, self, 0x20) != 0) {
            CALL_CDECL(0x54a2d0, p);
            FIELD(uint8_t, self, 0x20) = 0;
        }
        FIELD(uint32_t, self, 0x1c) = 0;
    }
    {
        uint32_t p = FIELD(uint32_t, self, 0x10);
        FIELD(uint32_t, self, 0xc) = 0x5dc0e8;
        if (p != 0 && FIELD(uint8_t, self, 0x14) != 0) {
            CALL_CDECL(0x54a2d0, p);
            FIELD(uint8_t, self, 0x14) = 0;
        }
        FIELD(uint32_t, self, 0x10) = 0;
    }
}
