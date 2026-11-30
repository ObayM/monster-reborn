#include "../decomp.h"

/* converts a packed 0x00BBGGRR colour to the pixel format selected by this+0x74 */
GAME_FN(0x4aa8d0, THISCALL, uint32_t, Color_ConvertToPixelFormat_4aa8d0, (uint8_t *self, uint32_t c)) {
    uint32_t r, g, b, t;
    if (c == 0xffffffff) return 0xffffffff;
    r = c & 0xff;
    g = (c >> 8) & 0xff;
    b = (c >> 16) & 0xff;
    switch (FIELD(uint32_t, self, 0x74)) {
    case 2:
        return c;
    case 3:
    case 10:
        t = (((g & 0xfc) | ((r & 0xf8) << 5)) << 3) & 0xffff;
        return t | (b >> 3);
    case 4:
    case 11:
        t = (((g & 0xf8) | ((r & 0xf8) << 5)) << 2) & 0xffff;
        return t | (b >> 3);
    case 5:
    case 7:
    case 12:
        return (r << 16) | (g << 8) | b;
    case 6:
    case 8:
    case 13:
        return c & 0xffffff;
    default:
        return 0xffffffff;
    }
}
