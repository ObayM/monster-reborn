#include "../decomp.h"

/* constructor that installs multiple vtables and initializes embedded subobjects */
GAME_FN(0x43a620, THISCALL, uint32_t, sub_43a620, (uint8_t *self)) {
    uint32_t old;

    FIELD(uint32_t, self, 0x00) = 0x5dabd8u;

    CALL_THIS(0x402850, self + 0x2a0, 1u);
    CALL_THIS(0x40eb30, self + 0x224);

    FIELD(uint32_t, self, 0x1c0) = 0x5daa98u;
    FIELD(uint32_t, self, 0x1c4) = 0x5daa58u;
    CALL_THIS(0x448db0, self + 0x1c4);
    FIELD(uint32_t, self, 0x1c4) = 0x5da448u;

    old = FIELD(uint32_t, self, 0x1ac);
    CALL_CDECL(0x54a2d0, old);
    FIELD(uint32_t, self, 0x1ac) = 0;
    FIELD(uint32_t, self, 0x1b0) = 0;
    FIELD(uint32_t, self, 0x1b4) = 0;

    CALL_STD(0x5c3c2d, (uint32_t)(self + 0x158), 0x10u, 5u, 0x40c330u);

    CALL_THIS(0x402850, self + 0x148, 1u);
    FIELD(uint32_t, self, 0xcc) = 0x5da4b0u;
    CALL_THIS(GAME_VAR(uint32_t, 0x5da4c4), self + 0xcc, 0x7fffffffu);
    CALL_THIS(0x41cdc0, self + 0x128);
    CALL_THIS(0x41cd70, self + 0x128);
    CALL_THIS(0x549630, self + 0xcc);

    CALL_THIS(0x402850, self + 0xbc, 1u);
    FIELD(uint32_t, self, 0x40) = 0x5da4b0u;
    CALL_THIS(GAME_VAR(uint32_t, 0x5da4c4), self + 0x40, 0x7fffffffu);
    CALL_THIS(0x41cdc0, self + 0x9c);
    CALL_THIS(0x41cd70, self + 0x9c);
    CALL_THIS(0x549630, self + 0x40);

    FIELD(uint32_t, self, 0x00) = 0x5dac44u;
    return CALL_THIS(0x45cfe0, self);
}
