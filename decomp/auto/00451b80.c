#include "../decomp.h"

/* constructor: sets up a duel-end effect object, loads "duel/effect/duelend.txt" with "Mege/y/", then calls Sound_Play */
GAME_FN(0x451b80, THISCALL, uint32_t, sub_451b80, (uint8_t *self, uint32_t a, uint32_t b)) {
    uint8_t *esi;
    uint32_t slot;
    uint32_t objA[4];
    uint32_t objB[4];
    uint32_t tmp[4];
    uint8_t dummy;
    uint32_t rA, rB;
    uint32_t ptr;

    CALL(sub_45cf80, self, 2);
    esi = self + 0x1c;
    FIELD(uint32_t, self, 0x18) = a;
    FIELD(uint32_t, self, 0x10) = b;
    FIELD(uint8_t, self, 0x14) = 1;
    slot = (uint32_t)esi;
    CALL(sub_549520, esi);
    FIELD(uint32_t, esi, 0) = 0x5da504;
    CALL(sub_44c710, esi + 0x5c);
    FIELD(uint32_t, esi, 0) = 0x5da4b0;
    FIELD(uint8_t, esi, 0x6c) = 0;
    FIELD(uint32_t, esi, 0x78) = 0;
    FIELD(uint32_t, esi, 0x74) = 0;
    FIELD(uint32_t, esi, 0x70) = 0;
    FIELD(uint8_t, esi, 0x7c) = (uint8_t)a;
    CALL(RefString_Release, esi + 0x7c, 0);
    FIELD(uint32_t, esi, 0) = 0x5da45c;
    FIELD(uint32_t, self, 0) = 0x5db344;
    rA = CALL(String_Construct, objA, (uint32_t)(const char *)STR(0x5ebd80, "duel/effect/duelend.txt"), (uint32_t)&slot);
    rB = CALL(String_Construct, objB, (uint32_t)(const char *)STR(0x5eb5e0, "Mege/y/"), (uint32_t)&dummy);
    CALL(StrCopyAppend_40eed0, tmp, rB, rA);
    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, esi, 0), 0), esi, tmp[0], tmp[1], tmp[2], tmp[3]);
    CALL(RefString_Release, objB, 1);
    ptr = objA[1];
    if (ptr != 0) {
        uint8_t c = FIELD(uint8_t, ptr - 1, 0);
        if (c == 0 || c == 0xff) {
            CALL(sub_54a2d0, ptr - 1);
        } else {
            FIELD(uint8_t, ptr - 1, 0) = (uint8_t)(c - 1);
        }
    }
    if (GAME_VAR(uint32_t, 0x5f3400) != 0 && FIELD(uint8_t, GAME_VAR(uint32_t, 0x5f3400), 4) == 0) {
        FIELD(uint8_t, GAME_VAR(uint32_t, 0x5f3400), 5) = 1;
        FIELD(uint32_t, GAME_VAR(uint32_t, 0x5f3400), 8) = 0;
        FIELD(uint32_t, GAME_VAR(uint32_t, 0x5f3400), 0x10) = 0x20;
    }
    CALL(Sound_Play, (a == 0) ? 0x20000009 : 0x2000000a, 0xf);
    return (uint32_t)self;
}
