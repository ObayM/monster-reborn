#include "../decomp.h"

/* destructor body for a multiply-inherited UI object: resets vtables, tears down sub-objects, drops a shared static refcount */
GAME_FN(0x41b080, THISCALL, uint32_t, sub_41b080, (uint8_t *self)) {
    uint8_t *p_dc, *p_c8, *p_b8, *p_1c;
    uint32_t eax;

    FIELD(uint32_t, self, 0) = 0x5da88c;
    p_dc = self + 0xdc;
    FIELD(uint32_t, p_dc, 0) = 0x5da90c;
    CALL_THIS(0x544a40, p_dc + 0x80);
    CALL_THIS(0x4a9db0, p_dc);

    p_c8 = self + 0xc8;
    FIELD(uint32_t, p_c8 + 4, 0) = 0x5da9f0;
    CALL_THIS(0x443050, p_c8 + 4);
    FIELD(uint32_t, p_c8 + 4, 0) = 0x5da448;
    FIELD(uint32_t, p_c8, 0) = 0x5da8dc;

    p_b8 = self + 0xb8;
    FIELD(uint32_t, p_b8, 0) = 0x5da904;
    eax = FIELD(uint32_t, p_b8, 8);
    if (eax != 0) {
        if (eax == (uint32_t)p_b8) {
            uint32_t obj = FIELD(uint32_t, p_b8, 4);
            if (obj != 0) {
                CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, obj, 0), 0), obj, 1);
            }
        } else {
            uint32_t prev = FIELD(uint32_t, p_b8, 0xc);
            FIELD(uint32_t, eax, 0xc) = prev;
            FIELD(uint32_t, FIELD(uint32_t, p_b8, 0xc), 8) = FIELD(uint32_t, p_b8, 8);
        }
        FIELD(uint32_t, p_b8, 0xc) = 0;
        FIELD(uint32_t, p_b8, 8) = 0;
    }
    FIELD(uint32_t, p_b8, 4) = 0;
    FIELD(uint32_t, p_b8, 0) = 0x5da448;

    eax = FIELD(uint32_t, self, 0xac);
    if (eax != 0) {
        uint8_t *hdr = (uint8_t *)(eax - 1);
        uint8_t c = *hdr;
        if (c == 0 || c == 0xff) {
            CALL_CDECL(0x54a2d0, hdr);
        } else {
            *hdr = (uint8_t)(c - 1);
        }
    }
    p_1c = self + 0x1c;
    FIELD(uint32_t, self, 0xac) = 0;
    FIELD(uint32_t, self, 0xb0) = 0;
    FIELD(uint32_t, self, 0xb4) = 0;

    CALL_THIS(0x402850, p_1c + 0x7c, 1);
    FIELD(uint32_t, p_1c, 0) = 0x5da4b0;
    CALL_THIS(GAME_VAR(uint32_t, 0x5da4c4), p_1c, 0x7fffffff);
    CALL_THIS(0x41cdc0, p_1c + 0x5c);
    CALL_THIS(0x41cd70, p_1c + 0x5c);
    CALL_THIS(0x549630, p_1c);

    FIELD(uint32_t, self, 0x18) = 0x5da888;

    GAME_VAR(uint32_t, 0x5f2ff0) = GAME_VAR(uint32_t, 0x5f2ff0) - 1;
    if (GAME_VAR(uint32_t, 0x5f2ff0) == 0) {
        uint32_t o = GAME_VAR(uint32_t, 0x5f2ff8);
        if (o != 0) {
            CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, o, 0), 0x34), o, 1);
            GAME_VAR(uint32_t, 0x5f2ff8) = 0;
        }
        o = GAME_VAR(uint32_t, 0x5f2ff4);
        if (o != 0) {
            CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, o, 0), 0x34), o, 1);
            GAME_VAR(uint32_t, 0x5f2ff4) = 0;
        }
    }

    return CALL_THIS(0x45cfe0, self);
}
