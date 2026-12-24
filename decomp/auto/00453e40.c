#include "../decomp.h"

/* Tears down an object: releases its tree/vector members, shared globals, refcounted buffer and subobjects. */
GAME_FN(0x453e40, THISCALL, uint32_t, sub_453e40, (uint8_t *self)) {
    uint32_t l10, l14, l20, l24, l28;
    uint32_t *r1, *r2;
    uint32_t u3, u4;
    uint32_t base;
    uint8_t *vec;
    uint32_t p, end, fn;
    uint32_t count, obj, vt;
    uint8_t *sub;
    uint32_t refp, buf;
    uint8_t al;
    uint32_t first, last;
    uint8_t *vec2;

    *(uint32_t *)(self + 0xa8) = 0x5da604u;
    base = (uint32_t)(self + 0xa8);
    l10 = base;

    r1 = (uint32_t *)CALL_THIS(0x413640u, 0x5f3328u, &l20, &l10);
    r2 = (uint32_t *)CALL_THIS(0x413620u, 0x5f3328u, &l24, &l10);

    u3 = *r1;
    u4 = *r2;

    l14 = 0u;
    CALL_CDECL(0x458de0u, u4, u3, &l14);
    CALL_THIS(0x412cd0u, 0x5f3328u, &l28, u4, u3);

    vec = base ? (uint8_t *)(base + 4u) : (uint8_t *)0;
    p = *(uint32_t *)(vec + 4);
    end = *(uint32_t *)(vec + 8);
    while (p != end) {
        fn = **(uint32_t **)p;
        CALL_THIS(fn, p, 0u);
        p += 0x10u;
    }

    CALL_CDECL(0x54a2d0u, *(uint32_t *)(vec + 4));
    *(uint32_t *)(vec + 4) = 0u;
    *(uint32_t *)(vec + 8) = 0u;
    *(uint32_t *)(vec + 12) = 0u;

    *(uint32_t *)(self + 0xa4) = 0x5da888u;

    count = GAME_VAR(uint32_t, 0x5f2ff0) - 1u;
    GAME_VAR(uint32_t, 0x5f2ff0) = count;
    if (count == 0u) {
        obj = GAME_VAR(uint32_t, 0x5f2ff8);
        if (obj != 0u) {
            vt = *(uint32_t *)obj;
            CALL_THIS(*(uint32_t *)(vt + 0x34), obj, 1u);
            GAME_VAR(uint32_t, 0x5f2ff8) = 0u;
        }
        obj = GAME_VAR(uint32_t, 0x5f2ff4);
        if (obj != 0u) {
            vt = *(uint32_t *)obj;
            CALL_THIS(*(uint32_t *)(vt + 0x34), obj, 1u);
            GAME_VAR(uint32_t, 0x5f2ff4) = 0u;
        }
    }

    sub = self + 0x18;
    refp = *(uint32_t *)(self + 0x98);
    if (refp != 0u) {
        buf = refp - 1u;
        al = *(uint8_t *)buf;
        if (al == 0u || al == 0xffu) {
            CALL_CDECL(0x54a2d0u, buf);
        } else {
            *(uint8_t *)buf = (uint8_t)(al - 1u);
        }
    }

    *(uint32_t *)(sub + 0x80) = 0u;
    *(uint32_t *)(sub + 0x84) = 0u;
    *(uint32_t *)(sub + 0x88) = 0u;
    *(uint32_t *)sub = 0x5da4b0u;

    CALL_THIS(GAME_VAR(uint32_t, 0x5da4c4), sub, 0x7fffffffu);

    last = *(uint32_t *)(sub + 0x64);
    first = *(uint32_t *)(sub + 0x60);
    vec2 = sub + 0x5c;
    CALL_THIS(0x413950u, vec2, first, last);
    CALL_THIS(0x41cd70u, vec2);
    CALL_THIS(0x549630u, sub);

    return CALL_THIS(0x45cfe0u, self);
}
