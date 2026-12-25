#include "../types/font.h"

/* Draws each line of the text, one line height apart. */
GAME_FN(0x545570, THISCALL, void, Font_DrawLines, (Font *self, uint32_t hdc, int32_t x, int32_t y, uint32_t arg)) {
    char buf[256];
    uint16_t wbuf[256];
    const char *src;
    char *dst;
    int32_t len;

    if (self->text.length == 0) {
        return;
    }
    src = (const char *)ADDR(String_Empty);
    if (FIELD(uint32_t, arg, 4) != 0) {
        src = (const char *)FIELD(uint32_t, arg, 4);
    }
    dst = buf;
    for (;;) {
        char c = *src++;
        *dst = c;
        if (c == '\n') {
            *dst = 0;
            CALL(String_MbstowcsThreadSafe, wbuf, buf, 0x100);
            len = (int32_t)CALL(WideStr_Len, wbuf);
            WIN32(TextOutW, hdc, x, y, wbuf, len);
            y += self->line_height;
            dst = buf;
        } else if (c == 0) {
            break;
        } else {
            dst++;
        }
    }
    CALL(String_MbstowcsThreadSafe, wbuf, buf, 0x100);
    len = (int32_t)CALL(WideStr_Len, wbuf);
    WIN32(TextOutW, hdc, x, y, wbuf, len);
}
