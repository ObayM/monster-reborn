#include "../decomp.h"

/* constructor for a duel-screen object: sets up sub-objects, loads the number font once, then runs its setup virtuals */
GAME_FN(0x413bc0, THISCALL, uint8_t *, DuelObj_Construct_413bc0, (uint8_t *self)) {
    uint8_t alloc_11 = ORIG_STACK(uint8_t, 0x11);
    uint8_t alloc_12 = ORIG_STACK(uint8_t, 0x12);
    uint8_t alloc_13 = ORIG_STACK(uint8_t, 0x13);
    uint32_t strAttack[4] = {0};
    uint32_t strMege[4] = {0};
    uint32_t arg[4] = {0};
    uint8_t *esi = self + 0x38;
    uint32_t cnt, p, c, a, b;
    int32_t i;

    CALL_THIS(0x45cf80, self, 1);
    FIELD(uint32_t, self, 0x10) = 0;
    CALL_THIS(0x549520, esi);
    FIELD(uint32_t, esi, 0) = 0x5da504;
    CALL_THIS(0x44c710, esi + 0x5c);
    FIELD(uint32_t, esi, 0) = 0x5da4b0;
    FIELD(uint8_t, esi, 0x6c) = 0;
    FIELD(uint32_t, esi, 0x78) = 0;
    FIELD(uint32_t, esi, 0x74) = 0;
    FIELD(uint32_t, esi, 0x70) = 0;
    FIELD(uint8_t, esi, 0x7c) = alloc_11;
    CALL_THIS(0x402850, esi + 0x7c, 0);
    FIELD(uint32_t, esi, 0) = 0x5da45c;
    FIELD(uint32_t, self, 0xc4) = 0x5da720;

    cnt = GAME_VAR(uint32_t, 0x5f33e8);
    GAME_VAR(uint32_t, 0x5f33e8) = cnt + 1;
    if (cnt == 0) {
        uint8_t *obj = (uint8_t *)CALL_CDECL(0x54a1d0, 0x8c);
        if (obj != NULL) {
            CALL_THIS(0x413890, obj);
            CALL_THIS(0x486050, obj + 0x7c, &alloc_11);
            FIELD(uint32_t, obj, 0) = 0x5da45c;
        }
        GAME_VAR(uint32_t, 0x5f33ec) = (uint32_t)obj;
        CALL_THIS(0x413db0, obj, (const char *)0x5eb7d4);
    }

    FIELD(uint32_t, self, 0xc8) = 0;
    FIELD(uint32_t, self, 0xcc) = 10;
    FIELD(uint32_t, self, 0) = 0x5da710;
    FIELD(uint32_t, self, 0xc) = 0x108;
    GAME_VAR(uint32_t, 0x5f2fc4) = (uint32_t)self;

    b = CALL_THIS(0x40e960, strAttack, (const char *)0x5eb7bc, &alloc_12);
    a = CALL_THIS(0x40e960, strMege, (const char *)0x5eb5e0, &alloc_13);
    CALL_CDECL(0x40eed0, arg, a, b);

    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, esi, 0), 0), esi, arg[0], arg[1], arg[2], arg[3]);

    p = strMege[1];
    if (p != 0) {
        c = FIELD(uint8_t, p - 1, 0);
        if (c == 0 || c == 0xff) {
            CALL_CDECL(0x54a2d0, p - 1);
        } else {
            FIELD(uint8_t, p - 1, 0) = (uint8_t)(c - 1);
        }
    }
    p = strAttack[1];
    strMege[1] = 0;
    strMege[2] = 0;
    strMege[3] = 0;
    if (p != 0) {
        c = FIELD(uint8_t, p - 1, 0);
        if (c == 0 || c == 0xff) {
            CALL_CDECL(0x54a2d0, p - 1);
        } else {
            FIELD(uint8_t, p - 1, 0) = (uint8_t)(c - 1);
        }
    }

    i = 0;
    do {
        CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, esi, 0), 8), esi, (uint32_t)i, 0xffffffff);
        i++;
    } while (i < 3);

    return self;
}
