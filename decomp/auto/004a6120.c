#include "../decomp.h"

/* classify a DirectDraw surface's pixel format via GetSurfaceDesc: returns 2..8 for known formats, 1 for unknown or failure, -1 for NULL */
GAME_FN(0x4a6120, CDECLCALL, int32_t, Surface_GetPixelFormatType, (uint32_t *surf)) {
    if (surf == NULL) {
        return -1;
    }
    uint32_t desc[27];
    desc[0] = 0x6c;
    for (int i = 1; i < 27; i++) {
        desc[i] = 0;
    }
    desc[26] = 0x1000;
    if (CALL_STD(((uint32_t *)*surf)[0x58 / 4], surf, desc) != 0) {
        return 1;
    }
    uint32_t red_mask = desc[22];
    uint32_t green_mask = desc[23];
    uint32_t blue_mask = desc[24];
    switch (desc[21]) {
    case 8:
        return 2;
    case 0x10:
        if (red_mask == 0xf800 && green_mask == 0x7e0 && blue_mask == 0x1f) return 3;
        if (red_mask == 0x7c00 && green_mask == 0x3e0 && blue_mask == 0x1f) return 4;
        break;
    case 0x18:
        if (red_mask == 0xff0000 && green_mask == 0xff00 && blue_mask == 0xff) return 5;
        if (red_mask == 0xff && green_mask == 0xff00 && blue_mask == 0xff0000) return 6;
        break;
    case 0x20:
        if (red_mask == 0xff0000 && green_mask == 0xff00 && blue_mask == 0xff) return 7;
        if (red_mask == 0xff && green_mask == 0xff00 && blue_mask == 0xff0000) return 8;
        break;
    }
    return 1;
}
