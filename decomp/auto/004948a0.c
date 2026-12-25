#include "../pictures.h"

/* opens the file name for it, and remembers the name; 1 when that failed */
struct str { uint32_t alloc; char *text; uint32_t len, room; };
static void assign(struct str *s, const char *from, uint32_t n)
{
    if (n > 0xfffffffd) CALL(String_ThrowLengthError);
    uint8_t *users = (uint8_t *)s->text - 1;
    if (s->text && *users && *users != 0xff) {
        if (!n) { --*users; s->text = 0; s->len = s->room = 0; return; }
        CALL(String_Grow, s, n);
    } else if (!n) { CALL(String_Tidy, s, 1); return; }
    else if (s->room > 0x1f || s->room < n) { CALL(String_Tidy, s, 1); CALL(String_Grow, s, n); }
    __builtin_memcpy(s->text, from, n);
    s->len = n;
    s->text[n] = 0;
}
GAME_FN(0x4948a0, THISCALL, uint32_t, MusicPlayer_Open, (uint8_t *self, const char *name))
{
    CALL_THIS(VIRTUAL(self, 0x14), self);
    uint32_t file = FIELD(uint32_t, self, 8), methods = FIELD(uint32_t, file, 0);
    uint32_t mode = CALL_THIS(VIRTUAL(self, 0x20), self);
    uint8_t opened = CALL_THIS(FIELD(uint32_t, methods, 0), file, name, mode);
    uint32_t n = 0;
    while (name[n]) n++;
    assign((struct str *)(self + 0x1c), name, n);
    CALL_THIS(VIRTUAL(self, 0x2c), self, 0);
    return !opened;
}
