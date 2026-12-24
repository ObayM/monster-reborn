#include "../decomp.h"

/* tears down the object's sub-objects: calls cleanup helpers, restores base vtables and releases a refcounted buffer */
GAME_FN(0x43f980, THISCALL, uint32_t, Obj_Teardown_43f980, (uint8_t *self)) {
    uint32_t p;
    uint8_t c;
    uint8_t *hdr;

    CALL_THIS(0x43e4f0, self + 0x120);
    CALL_THIS(0x43e4f0, self + 0xe8);
    CALL_THIS(0x402850, self + 0xd8, 1);
    FIELD(uint32_t, self, 0x5c) = 0x5da4b0;
    CALL_THIS(GAME_VAR(uint32_t, 0x5da4c4), self + 0x5c, 0x7fffffffu);
    CALL_THIS(0x41cdc0, self + 0xb8);
    CALL_THIS(0x41cd70, self + 0xb8);
    CALL_THIS(0x549630, self + 0x5c);
    FIELD(uint32_t, self, 0x4c) = 0x5da9f0;
    CALL_THIS(0x443050, self + 0x4c);
    FIELD(uint32_t, self, 0x4c) = 0x5da448;
    FIELD(uint32_t, self, 0x48) = 0x5da8dc;

    p = FIELD(uint32_t, self, 0x38);
    if (p != 0) {
        hdr = (uint8_t *)(p - 1);
        c = *hdr;
        if (c == 0 || c == 0xff) {
            CALL_CDECL(0x54a2d0, hdr);
        } else {
            *hdr = (uint8_t)(c - 1);
        }
    }
    FIELD(uint32_t, self, 0x38) = 0;
    FIELD(uint32_t, self, 0x3c) = 0;
    FIELD(uint32_t, self, 0x40) = 0;
    FIELD(uint32_t, self, 0x00) = 0x5dac44;
    return CALL_THIS(0x45cfe0, self);
}
