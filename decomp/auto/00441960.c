#include "../decomp.h"

/* Destructor-like cleanup of a composite game object and its subobjects. */
GAME_FN(0x441960, THISCALL, uint32_t, sub_441960, (void *self)) {
    uint8_t *base = (uint8_t *)self;
    uint32_t p = FIELD(uint32_t, base, 0x168);
    if (p != 0) {
        uint8_t *ref = (uint8_t *)(uint32_t)(p - 1);
        uint8_t c = *ref;
        if (c == 0 || c == 0xff) {
            CALL_CDECL(0x54a2d0, (uint32_t)(p - 1));
        } else {
            *ref = (uint8_t)(c - 1);
        }
    }
    FIELD(uint32_t, base, 0x168) = 0;
    FIELD(uint32_t, base, 0x16c) = 0;
    FIELD(uint32_t, base, 0x170) = 0;
    FIELD(uint32_t, base, 0xe8) = 0x5da4b0;
    CALL_THIS(GAME_VAR(uint32_t, 0x5da4c4), base + 0xe8, 0x7fffffff);
    CALL_THIS(0x413950, base + 0x144,
              FIELD(uint32_t, base, 0x148),
              FIELD(uint32_t, base, 0x14c));
    CALL_THIS(0x41cd70, base + 0x144);
    CALL_THIS(0x549630, base + 0xe8);
    CALL_THIS(0x402850, base + 0xd8, 1);
    FIELD(uint32_t, base, 0x5c) = 0x5da4b0;
    CALL_THIS(GAME_VAR(uint32_t, 0x5da4c4), base + 0x5c, 0x7fffffff);
    CALL_THIS(0x41cdc0, base + 0xb8);
    CALL_THIS(0x41cd70, base + 0xb8);
    CALL_THIS(0x549630, base + 0x5c);
    FIELD(uint32_t, base, 0x4c) = 0x5da9f0;
    CALL_THIS(0x443050, base + 0x4c);
    FIELD(uint32_t, base, 0x4c) = 0x5da448;
    FIELD(uint32_t, base, 0x48) = 0x5da8dc;
    CALL_THIS(0x402850, base + 0x34, 1);
    FIELD(uint32_t, base, 0x00) = 0x5dac44;
    return CALL_THIS(0x45cfe0, base);
}
