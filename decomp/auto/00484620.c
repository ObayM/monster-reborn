#include "../decomp.h"

/* constructs the object and initializes its embedded subobjects and vtables */
GAME_FN(0x484620, THISCALL, uint32_t, sub_484620, (uint8_t *self)) {
    uint8_t *p;

    FIELD(uint8_t, self, 0x08) = 0;
    FIELD(uint32_t, self, 0x0c) = 0;
    FIELD(uint32_t, self, 0x00) = 0x5db238u;

    p = self + 0x10;
    CALL_THIS(0x549520, p);
    FIELD(uint32_t, p, 0x00) = 0x5da504u;

    CALL_THIS(0x44c710, p + 0x5c);
    FIELD(uint32_t, p, 0x00) = 0x5da4b0u;
    FIELD(uint8_t, p, 0x6c) = 0;
    FIELD(uint32_t, p, 0x78) = 0;
    FIELD(uint32_t, p, 0x74) = 0;
    FIELD(uint32_t, p, 0x70) = 0;

    FIELD(uint8_t, p, 0x7c) = ORIG_STACK(uint8_t, 0x0f);
    CALL_THIS(0x402850, p + 0x7c, 0);
    FIELD(uint32_t, p, 0x00) = 0x5da45cu;

    FIELD(uint32_t, self, 0xac) = 0;
    FIELD(uint8_t, self, 0xa8) = ORIG_STACK(uint8_t, 0x0f);
    FIELD(uint32_t, self, 0xb0) = 0;
    FIELD(uint32_t, self, 0xb4) = 0;
    FIELD(uint32_t, self, 0xc0) = 0;
    FIELD(uint8_t, self, 0xbc) = ORIG_STACK(uint8_t, 0x0f);
    FIELD(uint32_t, self, 0xc4) = 0;
    FIELD(uint32_t, self, 0xc8) = 0;

    CALL_THIS(0x44e200, self + 0xdc);

    FIELD(uint8_t, self, 0xbf8) = ORIG_STACK(uint8_t, 0x0f);
    FIELD(uint32_t, self, 0xbfc) = 0;
    FIELD(uint32_t, self, 0xc00) = 0;
    FIELD(uint32_t, self, 0xc04) = 0;
    FIELD(uint32_t, self, 0x00) = 0x5dbca0u;

    return (uint32_t)(uintptr_t)self;
}
