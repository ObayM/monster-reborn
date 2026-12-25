#include "../decomp.h"

static void StrInit_41b3e0(void *s) { CALL(RefString_Release, s, 0); }
static void StrFree_41b3e0(void *s) { CALL(RefString_Release, s, 1); }
static uint32_t CLen_41b3e0(const char *p) { uint32_t n = 0; while (p[n]) n++; return n; }
static void StrAssign_41b3e0(void *s, const char *p) { CALL(String_AssignN, s, p, CLen_41b3e0(p)); }
static void StrAppendC_41b3e0(void *s, const char *p) { CALL(String_AppendN, s, p, CLen_41b3e0(p)); }

/* Builds the card info HTML text (name, level/attribute, type, desc, ATK/DEF) for the selected card and refreshes the display */
GAME_FN(0x41b3e0, THISCALL, void, CardInfo_Refresh, (void *self)) {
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
    if (CALL(Card_IsMonster, card) != 0) {
        uint8_t *e = me + 0x15c;
        uint32_t v;
        uint32_t r800, r7b0;
        CALL(sub_544b40, e, 0xffffffff);
        v = CALL(sub_40f650, 0);
        CALL(Font_SetByIndex, e, v);
        v = (uint16_t)CALL(Language_Get);
        v = (7 - (v == 0 ? 1 : 0)) * 2;
        CALL(sub_544b20, e, v);
        CALL(sub_544b70, e, 0x2bc);
        CALL(Obj_SetField18, e, FIELD(uint32_t, me, 0x1d8));
        r800 = CALL(Card_Defense, card) & 0xffff;
        r7b0 = CALL(Card_Attack, card) & 0xffff;
        CALL(Str_Format, e, (const char *)STR(0x5eb914, "ATK/%4d DEF/%4d"), r7b0, r800);
        CALL(TextSprite_Draw, me + 0xdc);
    }

    StrInit_41b3e0(s1);
    StrAssign_41b3e0(s1, (const char *)STR(0x5eb90c, "\"><B>"));
    p = (const char *)CALL(sub_41bb00, FIELD(uint32_t, me, 0x1cc));
    StrInit_41b3e0(s2);
    StrAssign_41b3e0(s2, p);
    StrInit_41b3e0(s3);
    StrAssign_41b3e0(s3, (const char *)STR(0x5eb8fc, "<FONT color=\"#"));
    n = CALL(StrCopyAppend_40eed0, r1, s3, s2);
    n = CALL(StrCopyAppend_40eed0, r2, n, s1);
    CALL(String_AssignSub, str, n, 0, GAME_VAR(uint32_t, String_NoPosition));
    StrFree_41b3e0(r2);
    StrFree_41b3e0(r1);
    StrFree_41b3e0(s3);
    StrFree_41b3e0(s2);
    StrFree_41b3e0(s1);

    p = (const char *)CALL(Card_Name, card);
    StrAppendC_41b3e0(str, p);
    StrAppendC_41b3e0(str, (const char *)STR(0x5eb8ec, "</B></FONT><BR>"));

    if (CALL(Card_IsMonster, card) != 0) {
        StrInit_41b3e0(s1);
        StrAssign_41b3e0(s1, (const char *)STR(0x5eb8e8, "\">["));
        p = (const char *)CALL(sub_41bb00, FIELD(uint32_t, me, 0x1d0));
        StrInit_41b3e0(s2);
        StrAssign_41b3e0(s2, p);
        StrInit_41b3e0(s3);
        StrAssign_41b3e0(s3, (const char *)STR(0x5eb8fc, "<FONT color=\"#"));
        n = CALL(StrCopyAppend_40eed0, r1, s3, s2);
        n = CALL(StrCopyAppend_40eed0, r2, n, s1);
        CALL(String_AppendSub, str, n, 0, GAME_VAR(uint32_t, String_NoPosition));
        StrFree_41b3e0(r2);
        StrFree_41b3e0(r1);
        StrFree_41b3e0(s3);
        StrFree_41b3e0(s2);
        StrFree_41b3e0(s1);
        n = CALL(Card_Type, card) & 0xffff;
        p = (const char *)CALL(Card_TypeText, n);
        StrAppendC_41b3e0(str, p);
        StrAppendC_41b3e0(str, (const char *)STR(0x5eb8d8, "]</FONT><BR>"));
    }

    StrInit_41b3e0(s1);
    StrAssign_41b3e0(s1, (const char *)0x5eb8d4);
    p = (const char *)CALL(sub_41bb00, FIELD(uint32_t, me, 0x1d4));
    StrInit_41b3e0(s2);
    StrAssign_41b3e0(s2, p);
    StrInit_41b3e0(s3);
    StrAssign_41b3e0(s3, (const char *)STR(0x5eb8fc, "<FONT color=\"#"));
    n = CALL(StrCopyAppend_40eed0, r1, s3, s2);
    n = CALL(StrCopyAppend_40eed0, r2, n, s1);
    CALL(String_AppendSub, str, n, 0, GAME_VAR(uint32_t, String_NoPosition));
    StrFree_41b3e0(r2);
    StrFree_41b3e0(r1);
    StrFree_41b3e0(s3);
    StrFree_41b3e0(s2);
    StrFree_41b3e0(s1);

    p = (const char *)CALL(Card_Text, card);
    StrAppendC_41b3e0(str, p);

    n = CLen_41b3e0((const char *)STR(0x5eb8c8, "</FONT><HR>"));
    cur = FIELD(uint32_t, str, 8);
    if (!((GAME_VAR(uint32_t, String_NoPosition) - cur) > n)) {
        CALL(Xlen_5c1ad6);
    }
    if (n != 0) {
        uint32_t newlen = FIELD(uint32_t, str, 8) + n;
        if ((uint8_t)CALL(StrBuf_Reserve, str, newlen, 0) != 0) {
            char *dst = FIELD(char *, str, 4) + FIELD(uint32_t, str, 8);
            const char *src = (const char *)STR(0x5eb8c8, "</FONT><HR>");
            uint32_t i;
            for (i = 0; i < n; i++) dst[i] = src[i];
            CALL(sub_402960, str, newlen);
        }
    }

    {
        uint32_t b = FIELD(uint32_t, str, 4);
        uint32_t arg = String_Empty;
        uint8_t *obj;
        if (b != 0) arg = b;
        CALL(sub_563110, FIELD(uint32_t, me, 0xbc), arg);
        obj = (uint8_t *)FIELD(uint32_t, me, 0xbc);
        FIELD(uint32_t, obj, 0x1c) = CALL(sub_40f650, 1);
        n = FIELD(uint32_t, me, 0x1c4) - FIELD(uint32_t, me, 0x1bc);
        FIELD(uint32_t, FIELD(uint32_t, me, 0xbc), 4) = n;
        CALL(sub_5630f0, FIELD(uint32_t, me, 0xbc), 0xe);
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
