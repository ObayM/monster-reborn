#include "../decomp.h"

/* initialises an object (vtable 0x5db800) and lazily creates the shared manager at 0x5f3380 */
GAME_FN(0x4638e0, THISCALL, uint32_t *, sub_4638e0, (uint32_t *self)) {
    CALL_THIS(0x45cf80, self, 1);
    CALL_THIS(0x4a9cc0, (uint8_t *)self + 0x10);

    FIELD(uint8_t,  self, 0xac) = 1;
    FIELD(uint32_t, self, 0x9c) = 0xffffffff;
    FIELD(uint32_t, self, 0xa8) = 0xffffffff;
    FIELD(uint8_t,  self, 0xc0) = 0;
    FIELD(uint8_t,  self, 0xc1) = 0;
    FIELD(uint8_t,  self, 0xc2) = 0;
    FIELD(uint8_t,  self, 0xc3) = 0;
    FIELD(uint8_t,  self, 0xc4) = 1;
    FIELD(uint32_t, self, 0xc8) = 0;
    FIELD(uint8_t,  self, 0xcd) = 1;
    FIELD(uint8_t,  self, 0xce) = 0;
    FIELD(uint8_t,  self, 0xd4) = 0;
    FIELD(uint8_t,  self, 0xd5) = 1;
    FIELD(uint32_t, self, 0x00) = 0x5db800;
    FIELD(uint32_t, self, 0xa4) = 0;
    FIELD(uint32_t, self, 0xa0) = 0;
    FIELD(uint32_t, self, 0xb4) = 0x10000;
    FIELD(uint32_t, self, 0xb0) = 0x10000;

    {
        int32_t old = GAME_VAR(int32_t, 0x5f33a4);
        GAME_VAR(int32_t, 0x5f33a4) = old + 1;
        if (old == 0) {
            uint32_t p = CALL_CDECL(0x54a1d0, 0x8c);
            if (p != 0) {
                CALL_THIS(0x549520, p);
                uint8_t b = ORIG_STACK(uint8_t, 0xb);
                FIELD(uint8_t,  p, 0x5c) = b;
                FIELD(uint32_t, p, 0x60) = 0;
                FIELD(uint32_t, p, 0x64) = 0;
                FIELD(uint32_t, p, 0x68) = 0;
                FIELD(uint8_t,  p, 0x6c) = 0;
                FIELD(uint32_t, p, 0x78) = 0;
                FIELD(uint32_t, p, 0x74) = 0;
                FIELD(uint32_t, p, 0x70) = 0;
                FIELD(uint8_t,  p, 0x7c) = b;
                FIELD(uint32_t, p, 0x80) = 0;
                FIELD(uint32_t, p, 0x84) = 0;
                FIELD(uint32_t, p, 0x88) = 0;
                FIELD(uint32_t, p, 0x00) = 0x5da45c;
            }
            GAME_VAR(uint32_t, 0x5f3380) = p;
        }
    }

    {
        uint32_t g = GAME_VAR(uint32_t, 0x5f33e0);
        FIELD(uint8_t,  self, 0xd6) = 0;
        FIELD(uint32_t, self, 0xd0) = g;
    }
    return self;
}
