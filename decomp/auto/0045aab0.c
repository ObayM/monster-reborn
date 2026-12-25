#include "../decomp.h"

typedef struct {
    uint8_t alloc;   /* 0x00 */
    char *ptr;       /* 0x04 */
    uint32_t len;    /* 0x08 */
    uint32_t cap;    /* 0x0c */
} LocalStr_45aab0;

/* copies a C string into a temporary string, hands it to obj, then configures obj's fields from a struct and this */
GAME_FN(0x45aab0, THISCALL, uint32_t, TextLayout_SetUpFont, (uint8_t *self, uint8_t *obj, uint8_t *st, const char *str)) {
    LocalStr_45aab0 s;
    uint32_t n = 0;
    const char *p = str;
    while (*p++) n++;
    s.alloc = (uint8_t)(uint32_t)str;
    s.ptr = 0;
    s.len = 0;
    s.cap = 0;
    if ((uint8_t)CALL(String_Reserve, &s, n, 1)) {
        char *d = s.ptr;
        uint32_t i;
        for (i = 0; i < n; i++) d[i] = str[i];
        s.ptr[n] = 0;
        s.len = n;
    }
    CALL(String_Assign, obj, &s);
    if (s.ptr) {
        uint8_t *c = (uint8_t *)s.ptr - 1;
        uint8_t v = *c;
        if (v == 0 || v == 0xff) {
            CALL(Mem_Free, c);
        } else {
            *c = (uint8_t)(v - 1);
        }
    }
    s.ptr = 0;
    s.len = 0;
    s.cap = 0;
    CALL(Font_SetWeight, obj, (st[0x58] == 0) ? 0x190 : 0x2bc);
    CALL(Font_SetHeight, obj, FIELD(uint32_t, st, 0x20));
    CALL(Font_SetFaceByIndex, obj, FIELD(uint32_t, st, 0x1c));
    if (self[0x380] == 0) {
        CALL(Font_SetColor, obj, FIELD(uint32_t, st, 0x24));
        CALL(Font_SetShadowColor, obj, FIELD(uint32_t, st, 0x14));
    } else {
        CALL(Font_SetColor, obj, FIELD(uint32_t, self, 0x384));
        CALL(Font_SetShadowColor, obj, FIELD(uint32_t, self, 0x388));
    }
    CALL(Font_SetItalic, obj, st[0x59]);
    CALL(Font_SetUnderline, obj, st[0x5a]);
    CALL(Font_SetStrikeout, obj, st[0x5b]);
    return CALL(Font_SetQuality, obj, 4);
}
