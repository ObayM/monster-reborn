#include "../types/font.h"

/* measures the wrapped ANSI text using the configured font and returns the required width and height */
GAME_FN(0x545350, THISCALL, uint32_t, Font_Measure,
        (Font *self, uint32_t *outWidth, uint32_t *outHeight)) {
    uint8_t narrow[256];
    uint16_t wide[256];
    int32_t extent[2];
    const uint8_t *src;
    uint8_t *dst;
    int32_t maxWidth;
    int32_t adj;
    uint32_t totalHeight;
    uint32_t font, hdc, oldObj;
    uint32_t len;

    *outWidth = 0;
    *outHeight = 0;
    if (self->text.length == 0) {
        return 1;
    }

    font = WIN32(CreateFontA,
        self->height,
        0, 0, 0,
        self->weight,
        self->italic,
        self->underline,
        self->strikeout,
        1, 0, 0,
        self->quality,
        0,
        String_Text(&self->face));
    if (font == 0) {
        return 1;
    }

    hdc = WIN32(CreateCompatibleDC, 0);
    oldObj = WIN32(SelectObject, hdc, font);

    src = (const uint8_t *)String_Text(&self->text);
    dst = narrow;
    maxWidth = 0;
    totalHeight = 0;

    for (;;) {
        uint8_t ch = *src++;
        *dst = ch;
        if (ch == 0x0a) {
            *dst = 0;
            CALL(String_MbstowcsThreadSafe, (uint32_t)wide, (uint32_t)narrow, 0x100);
            len = (uint32_t)CALL(WideStr_Len, (uint32_t)wide);
            WIN32(GetTextExtentPoint32W, hdc, (uint32_t)wide, len, (uint32_t)extent);

            totalHeight += self->line_height;
            if (self->italic != 0) {
                adj = self->height / 4;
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

    CALL(String_MbstowcsThreadSafe, (uint32_t)wide, (uint32_t)narrow, 0x100);
    len = (uint32_t)CALL(WideStr_Len, (uint32_t)wide);
    WIN32(GetTextExtentPoint32W, hdc, (uint32_t)wide, len, (uint32_t)extent);

    totalHeight += (uint32_t)extent[1];
    if (self->italic != 0) {
        adj = self->height / 4;
        extent[0] = (int32_t)((uint32_t)extent[0] + (uint32_t)adj);
    }
    if (maxWidth < extent[0]) {
        maxWidth = extent[0];
    }

    *outWidth = (uint32_t)maxWidth + 4u;
    *outHeight = totalHeight + 3u;

    WIN32(SelectObject, hdc, oldObj);
    WIN32(DeleteObject, font);
    WIN32(DeleteDC, hdc);

    return 0;
}
