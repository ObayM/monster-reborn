#include "../decomp.h"

/* constructor for the duel result (bust-up) screen: loads the win/lose/draw bust-up script and seeds a random value */
GAME_FN(0x415c90, THISCALL, uint32_t *, sub_415c90, (uint32_t *self)) {
    uint8_t al11 = 0, al12 = 0, al13 = 0;
    uint32_t bufA[4];
    uint32_t bufB[4];
    uint32_t tmp[4];
    uint32_t *sub = self + 7;
    uint32_t r, a, b, n, i, rem;
    const char *name;
    uint8_t *nameAlloc, *megeAlloc;
    uint32_t val;

    CALL(sub_45cf80, self, 2);
    self[4] = 0;
    CALL(sub_417f80, sub);
    CALL(sub_44c710, (uint8_t *)sub + 0x5c);
    sub[0] = 0x5da4b0;
    FIELD(uint8_t, sub, 0x6c) = 0;
    FIELD(uint32_t, sub, 0x78) = 0;
    FIELD(uint32_t, sub, 0x74) = 0;
    FIELD(uint32_t, sub, 0x70) = 0;
    CALL(sub_486050, (uint8_t *)sub + 0x7c, &al11);
    sub[0] = 0x5da45c;
    self[0] = 0x5da830;

    r = CALL(sub_44b9f0);
    if (r == 2) {
        name = (const char *)STR(0x5eb828, "bust_up/lose.txt");
        nameAlloc = &al13;
        megeAlloc = &al12;
        val = 0x10000059;
    } else if (r == 3) {
        name = (const char *)STR(0x5eb83c, "bust_up/draw.txt");
        nameAlloc = &al13;
        megeAlloc = &al12;
        val = 0x1000005c;
    } else {
        name = (const char *)STR(0x5eb850, "bust_up/win.txt");
        nameAlloc = &al12;
        megeAlloc = &al13;
        val = 0x1000005d;
    }

    a = CALL(String_Construct, bufA, name, nameAlloc);
    b = CALL(String_Construct, bufB, (const char *)STR(0x5eb5e0, "Mege/y/"), megeAlloc);
    CALL(StrCopyAppend_40eed0, tmp, b, a);
    CALL_THIS(((uint32_t *)sub[0])[0], sub, tmp[0], tmp[1], tmp[2], tmp[3]);
    CALL(RefString_Release, bufB, 1);
    CALL(RefString_Release, bufA, 1);
    self[5] = val;

    i = 0;
    n = CALL_THIS(((uint32_t *)sub[0])[0x24 / 4], sub);
    if ((int32_t)n > 0) {
        do {
            CALL_THIS(((uint32_t *)sub[0])[2], sub, i, 0xffffffff);
            i++;
            n = CALL_THIS(((uint32_t *)sub[0])[0x24 / 4], sub);
        } while ((int32_t)i < (int32_t)n);
    }

    rem = (uint32_t)(FIELD(int32_t, (uint32_t *)self[9], 4) % 1000);
    if (rem == 0) {
        self[6] = 0;
    } else {
        uint32_t v = CALL(MT_Next, 0x5f25e8);
        self[6] = v % rem;
    }

    if (GAME_VAR(uint32_t, 0x5f3400) != 0 && FIELD(uint8_t, GAME_VAR(uint32_t, 0x5f3400), 4) == 0) {
        FIELD(uint8_t, GAME_VAR(uint32_t, 0x5f3400), 5) = 1;
        FIELD(uint32_t, GAME_VAR(uint32_t, 0x5f3400), 8) = 3;
        FIELD(uint32_t, GAME_VAR(uint32_t, 0x5f3400), 0x10) = 0x20;
    }
    return self;
}
