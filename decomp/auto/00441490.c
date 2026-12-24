#include "../decomp.h"

/* destructor of a composite object: resets vtables, releases the shared static objects when the instance count hits zero, tears down members, then calls the base destructor */
GAME_FN(0x441490, THISCALL, uint32_t, sub_441490_441490, (uint32_t self)) {
    uint32_t p, s, b, q;
    uint8_t c;

    FIELD(uint32_t, self, 0xe8) = 0x5da888;
    GAME_VAR(int32_t, 0x5f2ff0) = GAME_VAR(int32_t, 0x5f2ff0) - 1;
    if (GAME_VAR(int32_t, 0x5f2ff0) == 0) {
        p = GAME_VAR(uint32_t, 0x5f2ff8);
        if (p != 0) {
            CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, p, 0), 0x34), p, 1);
            GAME_VAR(uint32_t, 0x5f2ff8) = 0;
        }
        p = GAME_VAR(uint32_t, 0x5f2ff4);
        if (p != 0) {
            CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, p, 0), 0x34), p, 1);
            GAME_VAR(uint32_t, 0x5f2ff4) = 0;
        }
    }

    s = self + 0x5c;
    CALL_THIS(0x402850, s + 0x7c, 1);
    FIELD(uint32_t, s, 0) = 0x5da4b0;
    CALL_THIS(GAME_VAR(uint32_t, 0x5da4c4), s, 0x7fffffff);
    b = s + 0x5c;
    CALL_THIS(0x41cdc0, b);
    CALL_THIS(0x41cd70, b);
    CALL_THIS(0x549630, s);

    b = self + 0x48;
    q = b + 4;
    FIELD(uint32_t, q, 0) = 0x5da9f0;
    CALL_THIS(0x443050, q);
    FIELD(uint32_t, q, 0) = 0x5da448;
    FIELD(uint32_t, b, 0) = 0x5da8dc;

    p = FIELD(uint32_t, self, 0x38);
    if (p != 0) {
        c = FIELD(uint8_t, p - 1, 0);
        if (c == 0 || c == 0xff) {
            CALL_CDECL(0x54a2d0, p - 1);
        } else {
            FIELD(uint8_t, p - 1, 0) = (uint8_t)(c - 1);
        }
    }
    FIELD(uint32_t, self, 0x38) = 0;
    FIELD(uint32_t, self, 0x3c) = 0;
    FIELD(uint32_t, self, 0x40) = 0;
    FIELD(uint32_t, self, 0) = 0x5dac44;
    return CALL_THIS(0x45cfe0, self);
}
