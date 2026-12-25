#include "../decomp.h"

/* Releases a referenced object, resets its sub-objects, and runs their cleanup destructors */
GAME_FN(0x445260, THISCALL, uint32_t, CleanupObject_445260, (uint8_t *self)) {
    uint8_t *base = self + 0x4d8;
    uint32_t p = FIELD(uint32_t, self, 0x558);

    if (p != 0) {
        uint8_t *hdr = (uint8_t *)(p - 1);
        uint8_t c = *hdr;
        if (c == 0 || c == 0xff) {
            CALL(sub_54a2d0, hdr);
        } else {
            *hdr = (uint8_t)(c - 1);
        }
    }

    FIELD(uint32_t, base, 0x80) = 0;
    FIELD(uint32_t, base, 0x84) = 0;
    FIELD(uint32_t, base, 0x88) = 0;

    FIELD(uint32_t, base, 0x00) = 0x5da4b0;
    CALL_THIS(GAME_VAR(uint32_t, 0x5da4c4), base, 0x7fffffff);

    CALL(Vec_Erase, base + 0x5c,
              FIELD(uint32_t, base, 0x60),
              FIELD(uint32_t, base, 0x64));
    CALL(OwnVec_Clear, base + 0x5c);
    CALL(sub_549630, base);
    CALL(sub_4a9db0, self + 0x458);
    CALL(sub_4a9db0, self + 0x3d8);

    FIELD(uint32_t, self, 0x3d4) = 0x5da888;

    uint32_t remaining = GAME_VAR(uint32_t, 0x5f2ff0) - 1;
    GAME_VAR(uint32_t, 0x5f2ff0) = remaining;

    if (remaining == 0) {
        uint32_t *obj = (uint32_t *)GAME_VAR(uint32_t, 0x5f2ff8);
        if (obj != 0) {
            uint32_t *vtbl = (uint32_t *)*obj;
            CALL_THIS(vtbl[0x34 / 4], obj, 1);
            GAME_VAR(uint32_t, 0x5f2ff8) = 0;
        }

        obj = (uint32_t *)GAME_VAR(uint32_t, 0x5f2ff4);
        if (obj != 0) {
            uint32_t *vtbl = (uint32_t *)*obj;
            CALL_THIS(vtbl[0x34 / 4], obj, 1);
            GAME_VAR(uint32_t, 0x5f2ff4) = 0;
        }
    }

    CALL(VectorDtorIterator_5c3c2d, (uint32_t)(self + 0x2d4), 0x20, 8, 0x445230);
    CALL(VectorDtorIterator_5c3c2d, (uint32_t)(self + 0x40), 0xdc, 3, 0x41aad0);

    return CALL(sub_45cfe0, self);
}
