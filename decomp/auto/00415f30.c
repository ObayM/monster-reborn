#include "../decomp.h"

/* tears down an object: releases a referenced block, clears its vector, and runs base cleanup */
GAME_FN(0x415f30, THISCALL, uint32_t, sub_415f30_415f30, (uint8_t *self)) {
    uint32_t obj = (uint32_t)(self + 0x1c);
    uint32_t p = FIELD(uint32_t, self, 0x9c);

    if (p != 0) {
        uint8_t *ref = (uint8_t *)(p - 1);
        uint8_t count = *ref;
        if (count == 0 || count == 0xff) {
            CALL_CDECL(0x54a2d0, ref);
        } else {
            *ref = (uint8_t)(count - 1);
        }
    }

    FIELD(uint32_t, self, 0x9c) = 0;
    FIELD(uint32_t, self, 0xa0) = 0;
    FIELD(uint32_t, self, 0xa4) = 0;

    FIELD(uint32_t, self, 0x1c) = 0x5da4b0;

    uint32_t fn = GAME_VAR(uint32_t, 0x5da4c4);
    CALL_THIS(fn, (uint8_t *)obj, 0x7fffffff);

    uint32_t begin = FIELD(uint32_t, self, 0x7c);
    uint32_t end = FIELD(uint32_t, self, 0x80);

    if (begin != end) {
        uint32_t cur = begin;
        do {
            CALL_THIS(0x40f0a0, (uint8_t *)cur, 0);
            cur += 8;
        } while (cur != end);
    }

    FIELD(uint32_t, self, 0x80) = begin;

    uint32_t cur = FIELD(uint32_t, self, 0x7c);
    while (cur != begin) {
        CALL_THIS(0x40f0a0, (uint8_t *)cur, 0);
        cur += 8;
    }

    uint32_t storage = FIELD(uint32_t, self, 0x7c);
    CALL_CDECL(0x54a2d0, storage);

    FIELD(uint32_t, self, 0x7c) = 0;
    FIELD(uint32_t, self, 0x80) = 0;
    FIELD(uint32_t, self, 0x84) = 0;

    CALL_THIS(0x549630, (uint8_t *)obj);
    return CALL_THIS(0x45cfe0, self);
}
