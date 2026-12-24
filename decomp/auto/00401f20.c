#include "../decomp.h"

/* gives the six font objects their names: each one's own, a part for the language, and the ending */
struct str { uint32_t alloc; char *text; int len, room; };
static int len(const char *s) { int n = 0; while (s[n]) n++; return n; }
/* the last one sets the length and the ending zero itself */
static void append(struct str *s, const char *more, int last)
{
    int n = len(more), all = s->len + n;
    if ((uint32_t)(GAME_VAR(int, 0x5da354) - s->len) <= (uint32_t)n) CALL_CDECL(0x5c1ad6);
    if (!n || !(uint8_t)CALL_THIS(0x402980, s, all, 0)) return;
    __builtin_memcpy(s->text + s->len, more, n);
    if (last) { s->len = all; s->text[all] = 0; }
    else CALL_THIS(0x402960, s, all);
}
GAME_FN(0x401f20, CDECLCALL, void, SetFontNames_401f20, (uint32_t language))
{
    static const uint32_t fonts[6] = { 0x5f25a8, 0x5f2578, 0x5f2548, 0x5f2518, 0x5f24e8, 0x5f24b8 };
    language &= 0xffff;
    for (uint32_t i = 0; i < 6; i++) {
        struct str s;
        const char *name = GAME_VAR(const char *, 0x5eb444 + i * 4);
        s.alloc = i * 4;
        CALL_THIS(0x402850, &s, 0);
        int n = len(name);
        if ((uint8_t)CALL_THIS(0x402980, &s, n, 1)) { __builtin_memcpy(s.text, name, n); CALL_THIS(0x402960, &s, n); }
        if (language == 0) CALL_THIS(0x4028a0, &s, 0x5eb4f0, len((char *)0x5eb4f0));
        else if (language <= 5) append(&s, (char *)(0x5eb4f0 - language * 4), 0);
        append(&s, (char *)0x5eb4d4, 1);
        CALL_THIS(FIELD(uint32_t, GAME_VAR(uint32_t, fonts[i]), 0x1c), fonts[i], &s);
        if (s.text) {
            uint8_t *users = (uint8_t *)s.text - 1;
            if (*users && *users != 0xff) --*users; else CALL_CDECL(0x54a2d0, users);
        }
    }
}
