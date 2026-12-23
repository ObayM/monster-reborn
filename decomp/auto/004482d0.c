#include "../decomp.h"

/* constructor for a game object; initializes many fields and nested sub-objects */
GAME_FN(0x4482d0, THISCALL, uint32_t, Ctor_4482d0, (uint8_t *self)) {
    uint32_t tmp[4];
    uint32_t r;
    uint8_t b;
    uint8_t *edi;

    FIELD(uint32_t, self, 0x08) = 0;
    FIELD(uint32_t, self, 0x04) = 0x5daa58u;
    FIELD(uint32_t, self, 0x10) = 0;
    FIELD(uint32_t, self, 0x0c) = 0;
    FIELD(uint32_t, self, 0x20) = 0;
    FIELD(uint32_t, self, 0x18) = 0;
    FIELD(uint32_t, self, 0x1c) = 0;
    FIELD(uint32_t, self, 0x14) = 0;
    FIELD(uint32_t, self, 0x2c) = 0xffffffffu;
    FIELD(uint32_t, self, 0x34) = 0xffffffffu;
    FIELD(uint32_t, self, 0x00) = 0x5daa60u;
    FIELD(uint32_t, self, 0x28) = 0;
    FIELD(uint8_t,  self, 0x3c) = 0;
    FIELD(uint32_t, self, 0x40) = 0x10;
    FIELD(uint32_t, self, 0x44) = 0x10;
    FIELD(uint32_t, self, 0x48) = 0x10;
    FIELD(uint32_t, self, 0x4c) = 0x80;
    FIELD(uint8_t,  self, 0x50) = 0;
    FIELD(uint32_t, self, 0x58) = 0;
    FIELD(uint32_t, self, 0x5c) = 0x70;
    FIELD(uint32_t, self, 0x54) = 0;

    r = CALL_CDECL(0x41c370);

    tmp[0] = 0x5daa58u;
    tmp[1] = r;
    tmp[2] = 0;
    tmp[3] = 0;
    CALL_THIS(0x41c0c0, self, tmp[0], tmp[1], tmp[2], tmp[3]);

    edi = self + 0x64;
    CALL_THIS(0x549520, edi);

    b = ORIG_STACK(uint8_t, 0x0f);
    FIELD(uint32_t, edi, 0x60) = 0;
    FIELD(uint8_t,  edi, 0x5c) = b;
    FIELD(uint32_t, edi, 0x64) = 0;
    FIELD(uint32_t, edi, 0x68) = 0;
    FIELD(uint32_t, edi, 0x00) = 0x5da4b0u;
    FIELD(uint8_t,  edi, 0x6c) = 0;
    FIELD(uint32_t, edi, 0x78) = 0;
    FIELD(uint32_t, edi, 0x74) = 0;
    FIELD(uint32_t, edi, 0x70) = 0;

    b = ORIG_STACK(uint8_t, 0x0f);
    FIELD(uint8_t, edi, 0x7c) = b;
    CALL_THIS(0x402850, edi + 0x7c, 0);

    FIELD(uint32_t, edi, 0x00) = 0x5da45cu;
    FIELD(uint32_t, self, 0x00) = 0x5db010u;

    return (uint32_t)self;
}
