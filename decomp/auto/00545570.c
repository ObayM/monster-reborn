#include "../decomp.h"

/* draws a multi-line ANSI string from param_5->str with TextOutW, advancing y by this->lineHeight per line */
GAME_FN(0x545570, THISCALL, void, Text_DrawLines_545570, (uint32_t self, uint32_t hdc, int32_t x, int32_t y, uint32_t arg)) {
    char buf[256];
    uint16_t wbuf[256];
    const char *src;
    char *dst;
    char c;
    int32_t len;

    if (FIELD(uint32_t, self, 0xc) == 0) {
        return;
    }
    src = (const char *)0x5da40c;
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
            CALL_CDECL(0x5c4cde, wbuf, buf, 0x100);
            len = (int32_t)CALL_CDECL(0x5c360e, wbuf);
            CALL_STD(GAME_VAR(uint32_t, 0x5da04c), hdc, x, y, wbuf, len);
            y += FIELD(int32_t, self, 0x38);
            dst = buf;
        } else if (c == 0) {
            break;
        } else {
            dst++;
        }
    }
    CALL_CDECL(0x5c4cde, wbuf, buf, 0x100);
    len = (int32_t)CALL_CDECL(0x5c360e, wbuf);
    CALL_STD(GAME_VAR(uint32_t, 0x5da04c), hdc, x, y, wbuf, len);
}
