#include "../decomp.h"

/* Draws each line of the text, one line height apart. */
GAME_FN(0x545570, THISCALL, void, Font_DrawLines, (uint32_t self, uint32_t hdc, int32_t x, int32_t y, uint32_t arg)) {
    char buf[256];
    uint16_t wbuf[256];
    const char *src;
    char *dst;
    char c;
    int32_t len;

    if (FIELD(uint32_t, self, 0xc) == 0) {
        return;
    }
    src = (const char *)ADDR(String_Empty);
    if (FIELD(uint32_t, arg, 4) != 0) {
        src = (const char *)FIELD(uint32_t, arg, 4);
    }
    dst = buf;
    for (;;) {
        c = *src;
        src++;
        *dst = c;
        if (c == '\n') {
            *dst = 0;
            CALL(String_MbstowcsThreadSafe, wbuf, buf, 0x100);
            len = (int32_t)CALL(WideStr_Len, wbuf);
            WIN32(TextOutW, hdc, x, y, wbuf, len);
            y += FIELD(int32_t, self, 0x38);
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
