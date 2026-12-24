#include "../decomp.h"

static void ReleaseRef_44d0d0(uint32_t p)
{
    uint8_t *base;
    uint8_t c;

    if (p == 0) {
        return;
    }
    base = (uint8_t *)(p - 1);
    c = *base;
    if (c == 0 || c == 0xff) {
        CALL_CDECL(0x54a2d0, base);
    } else {
        *base = (uint8_t)(c - 1);
    }
}

/* clears and reinitializes the two embedded subobjects */
GAME_FN(0x44d0d0, THISCALL, uint32_t, sub_44d0d0, (uint8_t *self)) {
    ReleaseRef_44d0d0(*(uint32_t *)(self + 0x18c));
    *(uint32_t *)(self + 0x18c) = 0;
    *(uint32_t *)(self + 0x190) = 0;
    *(uint32_t *)(self + 0x194) = 0;

    *(uint32_t *)(self + 0x10c) = 0x5da4b0;
    CALL_THIS(GAME_VAR(uint32_t, 0x5da4c4), self + 0x10c, 0x7fffffff);

    CALL_THIS(0x413950, self + 0x168,
              *(uint32_t *)(self + 0x16c),
              *(uint32_t *)(self + 0x170));
    CALL_THIS(0x41cd70, self + 0x168);
    CALL_THIS(0x549630, self + 0x10c);

    ReleaseRef_44d0d0(*(uint32_t *)(self + 0x100));
    *(uint32_t *)(self + 0x100) = 0;
    *(uint32_t *)(self + 0x104) = 0;
    *(uint32_t *)(self + 0x108) = 0;

    *(uint32_t *)(self + 0x80) = 0x5da4b0;
    CALL_THIS(GAME_VAR(uint32_t, 0x5da4c4), self + 0x80, 0x7fffffff);

    CALL_THIS(0x413950, self + 0xdc,
              *(uint32_t *)(self + 0xe0),
              *(uint32_t *)(self + 0xe4));
    CALL_STD(0x413a00,
             *(uint32_t *)(self + 0xe0),
             *(uint32_t *)(self + 0xe4));
    CALL_CDECL(0x54a2d0, *(uint32_t *)(self + 0xe0));
    *(uint32_t *)(self + 0xe0) = 0;
    *(uint32_t *)(self + 0xe4) = 0;
    *(uint32_t *)(self + 0xe8) = 0;

    CALL_THIS(0x549630, self + 0x80);
    return CALL_STD(0x5c3c2d, (uint32_t)self, 0x40, 2, 0x44cc40);
}
