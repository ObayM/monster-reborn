#include "../decomp.h"

/* constructor: sets vtable, stores two fields; first instance creates the shared number-font object and loads "Mege/y/duel/font/number.txt" into it */
GAME_FN(0x4839b0, THISCALL, uint32_t, sub_4839b0, (uint32_t *self, uint32_t param_2, uint32_t param_3)) {
    uint32_t *p;
    uint32_t strA[4];
    uint32_t strB[4];
    uint32_t buf[4];
    uint8_t dummyA, dummyB;
    uint32_t cnt;
    uint32_t a, b;

    self[0] = 0x5da720;
    cnt = GAME_VAR(uint32_t, 0x5f33e8);
    GAME_VAR(uint32_t, 0x5f33e8) = cnt + 1;
    if (cnt == 0) {
        p = (uint32_t *)CALL(new_54a1d0, 0x8c);
        if (p != NULL) {
            CALL(sub_549520, p);
            p[0] = 0x5da504;
            CALL(sub_44c710, (uint8_t *)p + 0x5c);
            p[0] = 0x5da4b0;
            FIELD(uint8_t, p, 0x6c) = 0;
            FIELD(uint32_t, p, 0x78) = 0;
            FIELD(uint32_t, p, 0x74) = 0;
            FIELD(uint32_t, p, 0x70) = 0;
            FIELD(uint8_t, p, 0x7c) = (uint8_t)param_2;
            CALL(RefString_Release, (uint8_t *)p + 0x7c, 0);
            p[0] = 0x5da45c;
        }
        GAME_VAR(uint32_t *, 0x5f33ec) = p;
        a = CALL(String_Construct, strA, (const char *)STR(0x5eb7d4, "duel/font/number.txt"), &dummyA);
        b = CALL(String_Construct, strB, (const char *)STR(0x5eb5e0, "Mege/y/"), &dummyB);
        CALL(StrCopyAppend_40eed0, buf, b, a);
        CALL_THIS(((uint32_t *)p[0])[0], p, buf[0], buf[1], buf[2], buf[3]);
        CALL(RefString_Release, strB, 1);
        if (strA[1] != 0) {
            uint8_t *rc = (uint8_t *)strA[1] - 1;
            uint8_t c = *rc;
            if (c == 0 || c == 0xff) {
                CALL(sub_54a2d0, rc);
            } else {
                *rc = (uint8_t)(c - 1);
            }
        }
    }
    self[1] = param_2;
    self[2] = param_3;
    return (uint32_t)self;
}
