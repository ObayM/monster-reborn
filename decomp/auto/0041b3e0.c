#include "../decomp.h"

static void StrInit_41b3e0(void *s) { CALL_THIS(0x402850, s, 0); }
static void StrFree_41b3e0(void *s) { CALL_THIS(0x402850, s, 1); }
static uint32_t CLen_41b3e0(const char *p) { uint32_t n = 0; while (p[n]) n++; return n; }
static void StrAssign_41b3e0(void *s, const char *p) { CALL_THIS(0x412b10, s, p, CLen_41b3e0(p)); }
static void StrAppendC_41b3e0(void *s, const char *p) { CALL_THIS(0x4028a0, s, p, CLen_41b3e0(p)); }

/* Builds the card info HTML text (name, level/attribute, type, desc, ATK/DEF) for the selected card and refreshes the display */
GAME_FN(0x41b3e0, THISCALL, void, CardInfo_Refresh_41b3e0, (void *self)) {
    uint8_t *me = (uint8_t *)self;
    uint32_t s1[4], s2[4], s3[4], r1[4], r2[4];
    uint32_t local80 = FIELD(uint32_t, me, 0x14);
    uint32_t card = FIELD(uint32_t, me, 0x10);
    uint8_t *str = me + 0xa8;
    const char *p;
    uint32_t n, cur;

    if (local80 == card) {
        CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, me, 0xc8), 0x10), me + 0xc8, 1);
        return;
    }
    FIELD(uint32_t, me, 0x14) = card;
    if (CALL_CDECL(0x402690, card) != 0) {
        uint8_t *e = me + 0x15c;
        uint32_t v;
        uint32_t r800, r7b0;
        CALL_THIS(0x544b40, e, 0xffffffff);
        v = CALL_CDECL(0x40f650, 0);
        CALL_THIS(0x544b80, e, v);
        v = (uint16_t)CALL_CDECL(0x5be130);
        v = (7 - (v == 0 ? 1 : 0)) * 2;
        CALL_THIS(0x544b20, e, v);
        CALL_THIS(0x544b70, e, 0x2bc);
        CALL_THIS(0x544b30, e, FIELD(uint32_t, me, 0x1d8));
        r800 = CALL_CDECL(0x402800, card) & 0xffff;
        r7b0 = CALL_CDECL(0x4027b0, card) & 0xffff;
        CALL_CDECL(0x5450c0, e, (const char *)0x5eb914, r7b0, r800);
        CALL_THIS(0x564900, me + 0xdc);
    }

    StrInit_41b3e0(s1);
    StrAssign_41b3e0(s1, (const char *)0x5eb90c);
    p = (const char *)CALL_CDECL(0x41bb00, FIELD(uint32_t, me, 0x1cc));
    StrInit_41b3e0(s2);
    StrAssign_41b3e0(s2, p);
    StrInit_41b3e0(s3);
    StrAssign_41b3e0(s3, (const char *)0x5eb8fc);
    n = CALL_CDECL(0x40eed0, r1, s3, s2);
    n = CALL_CDECL(0x40eed0, r2, n, s1);
    CALL_THIS(0x403f40, str, n, 0, GAME_VAR(uint32_t, 0x5da354));
    StrFree_41b3e0(r2);
    StrFree_41b3e0(r1);
    StrFree_41b3e0(s3);
    StrFree_41b3e0(s2);
    StrFree_41b3e0(s1);

    p = (const char *)CALL_CDECL(0x402290, card);
    StrAppendC_41b3e0(str, p);
    StrAppendC_41b3e0(str, (const char *)0x5eb8ec);

    if (CALL_CDECL(0x402690, card) != 0) {
        StrInit_41b3e0(s1);
        StrAssign_41b3e0(s1, (const char *)0x5eb8e8);
        p = (const char *)CALL_CDECL(0x41bb00, FIELD(uint32_t, me, 0x1d0));
        StrInit_41b3e0(s2);
        StrAssign_41b3e0(s2, p);
        StrInit_41b3e0(s3);
        StrAssign_41b3e0(s3, (const char *)0x5eb8fc);
        n = CALL_CDECL(0x40eed0, r1, s3, s2);
        n = CALL_CDECL(0x40eed0, r2, n, s1);
        CALL_THIS(0x404140, str, n, 0, GAME_VAR(uint32_t, 0x5da354));
        StrFree_41b3e0(r2);
        StrFree_41b3e0(r1);
        StrFree_41b3e0(s3);
        StrFree_41b3e0(s2);
        StrFree_41b3e0(s1);
        n = CALL_CDECL(0x4025d0, card) & 0xffff;
        p = (const char *)CALL_CDECL(0x402590, n);
        StrAppendC_41b3e0(str, p);
        StrAppendC_41b3e0(str, (const char *)0x5eb8d8);
    }

    StrInit_41b3e0(s1);
    StrAssign_41b3e0(s1, (const char *)0x5eb8d4);
    p = (const char *)CALL_CDECL(0x41bb00, FIELD(uint32_t, me, 0x1d4));
    StrInit_41b3e0(s2);
    StrAssign_41b3e0(s2, p);
    StrInit_41b3e0(s3);
    StrAssign_41b3e0(s3, (const char *)0x5eb8fc);
    n = CALL_CDECL(0x40eed0, r1, s3, s2);
    n = CALL_CDECL(0x40eed0, r2, n, s1);
    CALL_THIS(0x404140, str, n, 0, GAME_VAR(uint32_t, 0x5da354));
    StrFree_41b3e0(r2);
    StrFree_41b3e0(r1);
    StrFree_41b3e0(s3);
    StrFree_41b3e0(s2);
    StrFree_41b3e0(s1);

    p = (const char *)CALL_CDECL(0x4022b0, card);
    StrAppendC_41b3e0(str, p);

    n = CLen_41b3e0((const char *)0x5eb8c8);
    cur = FIELD(uint32_t, str, 8);
    if (!((GAME_VAR(uint32_t, 0x5da354) - cur) > n)) {
        CALL_CDECL(0x5c1ad6);
    }
    if (n != 0) {
        uint32_t newlen = FIELD(uint32_t, str, 8) + n;
        if ((uint8_t)CALL_THIS(0x402980, str, newlen, 0) != 0) {
            char *dst = FIELD(char *, str, 4) + FIELD(uint32_t, str, 8);
            const char *src = (const char *)0x5eb8c8;
            uint32_t i;
            for (i = 0; i < n; i++) dst[i] = src[i];
            CALL_THIS(0x402960, str, newlen);
        }
    }

    {
        uint32_t b = FIELD(uint32_t, str, 4);
        uint32_t arg = 0x5da40c;
        uint8_t *obj;
        if (b != 0) arg = b;
        CALL_THIS(0x563110, FIELD(uint32_t, me, 0xbc), arg);
        obj = (uint8_t *)FIELD(uint32_t, me, 0xbc);
        FIELD(uint32_t, obj, 0x1c) = CALL_CDECL(0x40f650, 1);
        n = FIELD(uint32_t, me, 0x1c4) - FIELD(uint32_t, me, 0x1bc);
        FIELD(uint32_t, FIELD(uint32_t, me, 0xbc), 4) = n;
        CALL_THIS(0x5630f0, FIELD(uint32_t, me, 0xbc), 0xe);
    }
    {
        uint8_t *sub = me + 0xc8;
        CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, sub, 0), 4), sub, FIELD(uint32_t, me, 0xbc));
        CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, sub, 0), 0xc), sub);
    }
    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, me, 0), 0x10), me);
    if ((int32_t)local80 > 0) {
        uint32_t o = GAME_VAR(uint32_t, 0x5f2ff8);
        CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, o, 0), 0xc), o, local80);
    }
}
