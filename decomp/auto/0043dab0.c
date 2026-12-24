#include "../decomp.h"

/* Releases a refcounted pointer, clears the object's fields, and tears down its subobjects and global singletons. */
GAME_FN(0x43dab0, THISCALL, uint32_t, sub_43dab0_43dab0, (uint8_t *self)) {
    uint8_t *esi = self + 0x20;
    uint32_t p = FIELD(uint32_t, self, 0xa0);
    if (p != 0) {
        uint8_t *hdr = (uint8_t *)p - 1;
        uint8_t c = *hdr;
        if (c == 0 || c == 0xff) {
            CALL_CDECL(0x54a2d0, hdr);
        } else {
            *hdr = (uint8_t)(c - 1);
        }
    }
    FIELD(uint32_t, esi, 0x80) = 0;
    FIELD(uint32_t, esi, 0x84) = 0;
    FIELD(uint32_t, esi, 0x88) = 0;
    FIELD(uint32_t, esi, 0x00) = 0x5da4b0;
    CALL_THIS(GAME_VAR(uint32_t, 0x5da4c4), esi, 0x7fffffff);

    {
        uint32_t last = FIELD(uint32_t, esi, 0x64);
        uint32_t first = FIELD(uint32_t, esi, 0x60);
        uint8_t *edi = esi + 0x5c;
        CALL_THIS(0x413950, edi, first, last);
        CALL_THIS(0x41cd70, edi);
    }
    CALL_THIS(0x549630, esi);
    FIELD(uint32_t, self, 0x1c) = 0x5da888;

    uint32_t count = GAME_VAR(uint32_t, 0x5f2ff0);
    count = count - 1;
    GAME_VAR(uint32_t, 0x5f2ff0) = count;
    if (count == 0) {
        uint8_t *obj = (uint8_t *)GAME_VAR(uint32_t, 0x5f2ff8);
        if (obj != 0) {
            uint8_t *vtbl = (uint8_t *)FIELD(uint32_t, obj, 0);
            CALL_THIS(FIELD(uint32_t, vtbl, 0x34), obj, 1);
            GAME_VAR(uint32_t, 0x5f2ff8) = 0;
        }
        obj = (uint8_t *)GAME_VAR(uint32_t, 0x5f2ff4);
        if (obj != 0) {
            uint8_t *vtbl = (uint8_t *)FIELD(uint32_t, obj, 0);
            CALL_THIS(FIELD(uint32_t, vtbl, 0x34), obj, 1);
            GAME_VAR(uint32_t, 0x5f2ff4) = 0;
        }
    }
    return CALL_THIS(0x45cfe0, self);
}
