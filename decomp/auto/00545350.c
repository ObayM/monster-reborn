#include "../decomp.h"


/* measures the wrapped ANSI text using the configured font and returns the required width and height */
GAME_FN(0x545350, THISCALL, uint32_t, Font_Measure_545350,
        (uint8_t *self, uint32_t *outWidth, uint32_t *outHeight)) {
    uint8_t narrow[256];
    uint16_t wide[256];
    int32_t extent[2];
    const uint8_t *src;
    uint8_t *dst;
    int32_t maxWidth;
    int32_t adj;
    uint32_t totalHeight;
    uint32_t font, hdc, oldObj;
    uint32_t faceAddr, textAddr;
    uint32_t len;

    *outWidth = 0;
    *outHeight = 0;
    if (FIELD(uint32_t, self, 0x0c) == 0) {
        return 1;
    }

    faceAddr = FIELD(uint32_t, self, 0x2c);
    if (faceAddr == 0) {
        faceAddr = 0x5da40c;
    }

    font = CALL_STD(GAME_VAR(uint32_t, 0x5da028), 
        FIELD(int32_t, self, 0x24),
        0, 0, 0,
        FIELD(int32_t, self, 0x3c),
        (uint32_t)FIELD(uint8_t, self, 0x40),
        (uint32_t)FIELD(uint8_t, self, 0x41),
        (uint32_t)FIELD(uint8_t, self, 0x42),
        1, 0, 0,
        FIELD(uint32_t, self, 0x14),
        0,
        (const char *)faceAddr);
    if (font == 0) {
        return 1;
    }

    hdc = CALL_STD(GAME_VAR(uint32_t, 0x5da044), 0);
    oldObj = CALL_STD(GAME_VAR(uint32_t, 0x5da048), hdc, font);

    textAddr = FIELD(uint32_t, self, 0x08);
    src = (const uint8_t *)(textAddr != 0 ? textAddr : 0x5da40c);
    dst = narrow;
    maxWidth = 0;
    totalHeight = 0;

    for (;;) {
        uint8_t ch = *src++;
        *dst = ch;
        if (ch == 0x0a) {
            *dst = 0;
            CALL_CDECL(0x5c4cde, (uint32_t)wide, (uint32_t)narrow, 0x100);
            len = CALL_CDECL(0x5c360e, (uint32_t)wide);
            CALL_STD(GAME_VAR(uint32_t, 0x5da024), hdc, (uint32_t)wide, len, (uint32_t)extent);

            totalHeight += FIELD(uint32_t, self, 0x38);
            if (FIELD(uint8_t, self, 0x40) != 0) {
                adj = FIELD(int32_t, self, 0x24) / 4;
                extent[0] = (int32_t)((uint32_t)extent[0] + (uint32_t)adj);
            }
            if (maxWidth < extent[0]) {
                maxWidth = extent[0];
            }
            dst = narrow;
        } else if (ch == 0) {
            break;
        } else {
            dst++;
        }
    }

    CALL_CDECL(0x5c4cde, (uint32_t)wide, (uint32_t)narrow, 0x100);
    len = CALL_CDECL(0x5c360e, (uint32_t)wide);
    CALL_STD(GAME_VAR(uint32_t, 0x5da024), hdc, (uint32_t)wide, len, (uint32_t)extent);

    totalHeight += (uint32_t)extent[1];
    if (FIELD(uint8_t, self, 0x40) != 0) {
        adj = FIELD(int32_t, self, 0x24) / 4;
        extent[0] = (int32_t)((uint32_t)extent[0] + (uint32_t)adj);
    }
    if (maxWidth < extent[0]) {
        maxWidth = extent[0];
    }

    *outWidth = (uint32_t)maxWidth + 4u;
    *outHeight = totalHeight + 3u;

    CALL_STD(GAME_VAR(uint32_t, 0x5da048), hdc, oldObj);
    CALL_STD(GAME_VAR(uint32_t, 0x5da03c), font);
    CALL_STD(GAME_VAR(uint32_t, 0x5da038), hdc);

    return 0;
}
