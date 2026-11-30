#include "../decomp.h"

/* classify a DirectDraw surface's pixel format via GetSurfaceDesc: returns 2..8 for known formats, 1 for unknown or failure, -1 for NULL */
GAME_FN(0x4a6120, CDECLCALL, int32_t, Surface_GetPixelFormatType_4a6120, (uint32_t *surf)) {
    uint32_t d[27];
    uint32_t i;
    uint32_t r, g, b;
    if (surf == NULL) {
        return -1;
    }
    d[0] = 0x6c;
    for (i = 1; i < 27; i++) d[i] = 0;
    d[26] = 0x1000;
    if (CALL_STD(((uint32_t *)*surf)[0x58 / 4], surf, d) != 0) {
        return 1;
    }
    r = d[22]; g = d[23]; b = d[24];
    switch (d[21]) {
    case 8:
        return 2;
    case 0x10:
        if (r == 0xf800) {
            if (g == 0x7e0 && b == 0x1f) return 3;
        } else if (r == 0x7c00 && g == 0x3e0 && b == 0x1f) {
            return 4;
        }
        break;
    case 0x18:
        if (r == 0xff0000) {
            if (g == 0xff00 && b == 0xff) return 5;
        } else if (r == 0xff && g == 0xff00 && b == 0xff0000) {
            return 6;
        }
        break;
    case 0x20:
        if (r == 0xff0000) {
            if (g == 0xff00 && b == 0xff) return 7;
        } else if (r == 0xff && g == 0xff00 && b == 0xff0000) {
            return 8;
        }
        break;
    }
    return 1;
}
