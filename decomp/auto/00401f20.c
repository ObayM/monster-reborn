#include "../decomp.h"

/* gives the six font objects their names: each one's own, a part for the language, and the ending */
struct str { uint32_t alloc; char *text; int len, room; };
static int len(const char *s) { int n = 0; while (s[n]) n++; return n; }
/* the last one sets the length and the ending zero itself */
static void append(struct str *s, const char *more, int last)
{
    int n = len(more), all = s->len + n;
    if ((uint32_t)(GAME_VAR(int, ADDR(String_NoPosition)) - s->len) <= (uint32_t)n) CALL(String_ThrowLengthError);
    if (!n || !(uint8_t)CALL(String_Reserve, s, all, 0)) return;
    __builtin_memcpy(s->text + s->len, more, n);
    if (last) { s->len = all; s->text[all] = 0; }
    else CALL(String_SetLength, s, all);
}
/* Names the six card and dialog files for a language. */
GAME_FN(0x401f20, CDECLCALL, void, DataFile_SetLanguageNames, (uint32_t language))
{
    static const uint32_t fonts[6] = { ADDR(CardName_File), ADDR(CardIndex_File), ADDR(CardDesc_File), ADDR(CardSort_File), ADDR(DialogIndex_File), ADDR(DialogText_File) };
    language &= 0xffff;
    for (uint32_t i = 0; i < 6; i++) {
        struct str s;
        const char *name = GAME_VAR(const char *, ADDR(DataFile_BaseNames) + i * 4);
        s.alloc = i * 4;
        CALL(String_Tidy, &s, 0);
        int n = len(name);
        if ((uint8_t)CALL(String_Reserve, &s, n, 1)) { __builtin_memcpy(s.text, name, n); CALL(String_SetLength, &s, n); }
        if (language == 0) CALL(String_AppendN, &s, STR(0x5eb4f0, "JPN"), len((char *)STR(0x5eb4f0, "JPN")));
        else if (language <= 5) append(&s, (char *)(STR(0x5eb4f0, "JPN") - language * 4), 0);
        append(&s, (char *)STR(0x5eb4d4, ".bin"), 1);
        CALL_THIS(FIELD(uint32_t, GAME_VAR(uint32_t, fonts[i]), 0x1c), fonts[i], &s);
        if (s.text) {
            uint8_t *users = (uint8_t *)s.text - 1;
            if (*users && *users != 0xff) --*users; else CALL(Mem_Free, users);
        }
    }
}
