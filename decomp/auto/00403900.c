#include "../decomp.h"

/* plays the "bust_up/reaction" voice/graphic reaction file for a life-point change, picking one of 6 levels */
typedef struct RStr {
    uint8_t b;      /* 0x00 */
    char pad[3];
    char *p;        /* 0x04 */
    uint32_t len;   /* 0x08 */
    uint32_t cap;   /* 0x0c */
} RStr;
_Static_assert(offsetof(RStr, p) == 4 && offsetof(RStr, len) == 8 && offsetof(RStr, cap) == 0xc, "RStr");

GAME_FN(0x403900, CDECLCALL, void, BustUpReaction_403900, (uint32_t player, uint32_t unused, int32_t delta)) {
    RStr a, t1, t2;
    uint16_t lp;
    int32_t idx;
    uint32_t len, i, r, v;
    uint32_t tmp;
    char *s;
    const char *src;

    if (player != (((uint8_t)~GAME_VAR(uint8_t, Duel_Seats)) & 1u)) return;
    if (delta >= 0) return;
    lp = FIELD(uint16_t, (void *)Player_LifePoints, (player & 1u) * 3396u);
    if (lp == 0) return;

    if ((int32_t)((uint32_t)lp + (uint32_t)delta) <= 0) {
        idx = 5;
    } else if (lp <= 0xfa0) {
        int32_t n = (int32_t)(0u - (uint32_t)delta);
        if (n > 0x7d0) idx = 4;
        else idx = (n <= 0x3e8) + 2;
    } else {
        int32_t q = (int32_t)(-1 - delta) / 500;
        idx = q - 1;
        if (idx > 3) idx = 3;
        else if (idx < 0) idx = 0;
    }

    FIELD(uint8_t, &a, 0) = (uint8_t)player;
    CALL(RefString_Release, &a, 0);
    src = (const char *)STR(0x5eb564, "bust_up/reaction");
    len = 0;
    while (src[len] != 0) len++;
    if ((uint8_t)CALL(StrBuf_Reserve, &a, len, 1) != 0) {
        for (i = 0; i < len; i++) a.p[i] = src[i];
        a.len = len;
        a.p[len] = 0;
    }

    v = (uint32_t)FIELD(int32_t, (void *)0x5da3c0, idx * 4);
    r = CALL(sub_402fb0, &t1, v, (uint32_t)((int32_t)v >> 31), 2);
    r = CALL(String_ConcatCStr_404300, &t2, r, 0x5eb55c);
    CALL(String_AppendSub, &a, r, 0, GAME_VAR(uint32_t, String_NoPosition));

    s = t2.p;
    if (s != 0) {
        uint8_t c = (uint8_t)s[-1];
        if (c == 0 || c == 0xff) CALL(Mem_Free, s - 1);
        else s[-1] = (char)(c - 1);
    }
    s = t1.p;
    t2.p = 0; t2.len = 0; t2.cap = 0;
    if (s != 0) {
        uint8_t c = (uint8_t)s[-1];
        if (c == 0 || c == 0xff) CALL(Mem_Free, s - 1);
        else s[-1] = (char)(c - 1);
    }

    tmp = CALL(Mem_Alloc, 0xbc);
    if (tmp == 0) {
        r = 0;
    } else {
        const char *nm = a.p;
        if (nm == 0) nm = (const char *)String_Empty;
        r = CALL(sub_4166f0, tmp, nm, (uint32_t)idx + 0x10000045u, 1);
    }
    CALL(sub_44bad0, r);

    s = a.p;
    if (s != 0) {
        uint8_t c = (uint8_t)s[-1];
        if (c != 0 && c != 0xff) {
            s[-1] = (char)(c - 1);
            return;
        }
        CALL(Mem_Free, s - 1);
    }
}
