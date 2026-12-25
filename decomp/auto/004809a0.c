#include "../decomp.h"

static void StrRelease_480a(uint8_t *p) {
    if (p) {
        uint8_t c = p[-1];
        if (c == 0 || c == 0xff) {
            CALL(sub_54a2d0, p - 1);
        } else {
            p[-1] = (uint8_t)(c - 1);
        }
    }
}

/* duel phase-name object constructor: sets up base/sub-objects, builds "Mege/y/" + "duel/phase_name/phase_name.txt" and passes it to vtable[0] of the sub-object */
GAME_FN(0x4809a0, THISCALL, uint32_t, DuelPhaseName_Ctor, (uint8_t *self)) {
    uint8_t dummy[2] = {0, 0};
    uint32_t s1[4];
    uint32_t s2[4];
    uint32_t tmp[4];
    uint8_t *sub = self + 0x10;
    uint32_t r1, r2;

    CALL(sub_45cf80, self, 1);
    CALL(sub_549520, sub);
    FIELD(uint32_t, sub, 0) = 0x5da504;
    CALL(sub_44c710, sub + 0x5c);
    FIELD(uint32_t, sub, 0) = 0x5da4b0;
    FIELD(uint8_t, sub, 0x6c) = 0;
    FIELD(uint32_t, sub, 0x78) = 0;
    FIELD(uint32_t, sub, 0x74) = 0;
    FIELD(uint32_t, sub, 0x70) = 0;
    FIELD(uint8_t, sub, 0x7c) = ORIG_STACK(uint8_t, 0x12);
    CALL(RefString_Release, sub + 0x7c, 0);
    FIELD(uint32_t, sub, 0) = 0x5da45c;
    FIELD(uint32_t, self, 0xa0) = 0xffffffff;
    FIELD(uint32_t, self, 0xa4) = 0;
    FIELD(uint32_t, self, 0) = 0x5dbb1c;
    FIELD(uint32_t, self, 0xc) = 0x700;
    r1 = CALL(String_Construct, s1, (uint32_t)STR(0x5ec768, "duel/phase_name/phase_name.txt"), (uint32_t)&dummy[0]);
    r2 = CALL(String_Construct, s2, (uint32_t)STR(0x5eb5e0, "Mege/y/"), (uint32_t)&dummy[1]);
    CALL(StrCopyAppend_40eed0, (uint32_t)tmp, r2, r1);
    CALL_THIS(((uint32_t *)FIELD(uint32_t, sub, 0))[0], sub, tmp[0], tmp[1], tmp[2], tmp[3]);

    StrRelease_480a((uint8_t *)s2[1]);
    s2[1] = 0;
    s2[2] = 0;
    s2[3] = 0;
    StrRelease_480a((uint8_t *)s1[1]);
    return (uint32_t)self;
}
