#include "../decomp.h"

/* checks the name with Resource_Load, then re-checks it combined with each 16-byte entry of the global list at 0x5f6dc4; returns 0 as soon as any check fails */
GAME_FN(0x543170, THISCALL, uint32_t, sub_543170, (uint32_t self, uint32_t name)) {
    uint32_t tmp2[4];
    uint32_t tmp1[4];
    uint32_t res;
    uint32_t esi;
    uint32_t a;
    uint32_t r;
    uint8_t *p;
    uint8_t c;

    res = CALL(Resource_Load, self, name);
    if (res == 0) return 0;
    if (GAME_VAR(uint32_t, 0x5f6dc4) == 0) return res;
    esi = FIELD(uint32_t, GAME_VAR(uint32_t, 0x5f6dc4), 4);
    if (esi == FIELD(uint32_t, GAME_VAR(uint32_t, 0x5f6dc4), 8)) return res;
    do {
        a = CALL(String_CopyAppendChar, (uint32_t)tmp1, esi, 0x2f);
        r = CALL(StrCopyAppend_40eed0, (uint32_t)tmp2, a, name);
        res = CALL(Resource_Load, self, r);

        p = (uint8_t *)tmp2[1];
        if (p != 0) {
            c = p[-1];
            if (c == 0 || c == 0xff) {
                CALL(sub_54a2d0, (uint32_t)(p - 1));
            } else {
                p[-1] = (uint8_t)(c - 1);
            }
        }
        tmp2[1] = 0;
        tmp2[2] = 0;
        tmp2[3] = 0;

        p = (uint8_t *)tmp1[1];
        if (p != 0) {
            c = p[-1];
            if (c == 0 || c == 0xff) {
                CALL(sub_54a2d0, (uint32_t)(p - 1));
            } else {
                p[-1] = (uint8_t)(c - 1);
            }
        }
        tmp1[1] = 0;
        tmp1[2] = 0;
        tmp1[3] = 0;

        if (res == 0) return 0;
        esi += 0x10;
    } while (esi != FIELD(uint32_t, GAME_VAR(uint32_t, 0x5f6dc4), 8));
    return res;
}
