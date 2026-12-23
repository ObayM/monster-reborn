#include "../decomp.h"

/* tears down the members of an object: releases the string at +0xfc, destroys the 8-byte-element array at +0xdc,
   resets the sub-object at +0x7c, then destroys the sub-object at +0x24 and the base at +0x00 */
GAME_FN(0x44ffa0, THISCALL, uint32_t, Obj_Cleanup_44ffa0, (uint8_t *self)) {
    uint32_t p, begin, end;

    CALL_THIS(0x4a9db0, self + 0x108);

    p = FIELD(uint32_t, self, 0xfc);
    if (p != 0) {
        uint8_t c = *(uint8_t *)(p - 1);
        if (c == 0 || c == 0xff) {
            CALL_CDECL(0x54a2d0, (uint8_t *)(p - 1));
        } else {
            *(uint8_t *)(p - 1) = (uint8_t)(c - 1);
        }
    }
    FIELD(uint32_t, self, 0xfc) = 0;
    FIELD(uint32_t, self, 0x100) = 0;
    FIELD(uint32_t, self, 0x104) = 0;

    FIELD(uint32_t, self, 0x7c) = 0x5da4b0;

    CALL_THIS(GAME_VAR(uint32_t, 0x5da4c4), self + 0x7c, 0x7fffffff);

    /* the original's first loop (call 0x40f0d0) is unreachable: cmp edi,edi always sets ZF */
    end = FIELD(uint32_t, self, 0xe0);
    begin = FIELD(uint32_t, self, 0xdc);
    end = FIELD(uint32_t, self, 0xe0);
    for (p = begin; p != end; p += 8) {
        CALL_THIS(0x40f0a0, (uint8_t *)p, 0);
    }
    FIELD(uint32_t, self, 0xe0) = begin;

    /* the original's second loop is a no-op: counter starts equal to [self+0xdc] == begin */
    begin = FIELD(uint32_t, self, 0xdc);
    CALL_CDECL(0x54a2d0, (uint8_t *)begin);
    FIELD(uint32_t, self, 0xdc) = 0;
    FIELD(uint32_t, self, 0xe0) = 0;
    FIELD(uint32_t, self, 0xe4) = 0;

    CALL_THIS(0x549630, self + 0x7c);
    CALL_THIS(0x41eed0, self + 0x24);
    return CALL_THIS(0x45cfe0, self);
}
