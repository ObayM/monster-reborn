#include "../types/surface.h"

/* resets a GDI-backed surface: frees DC and bitmap, releases child objects, trims the file name buffer, clears state */
GAME_FN(0x4a9e80, THISCALL, uint32_t, Surface_Release, (uint8_t *self)) {
    Surface *surface = (Surface *)self;

    if (surface->dib != 0) {
        surface->owns_pixels = 0;
        if (surface->dc != 0) {
            WIN32(DeleteDC, surface->dc);
            surface->dc = 0;
        }
        if (surface->dib != 0) {
            WIN32(DeleteObject, surface->dib);
            surface->dib = 0;
        }
    }
    if (surface->owns_pixels != 0) {
        uint32_t format = surface->format;
        if (format == PIXELS_555 || format == PIXELS_ALPHA565 || format == PIXELS_ALPHA555
                || format == PIXELS_RGBA32 || format == PIXELS_BGRA32) {
            CALL(Mem_Free, surface->pixels);
        }
        surface->owns_pixels = 0;
    }

    uint32_t ddraw = surface->ddraw;
    if (ddraw != 0) {
        CALL_STD(FIELD(uint32_t, FIELD(uint32_t, ddraw, 0), 8), ddraw);
        surface->ddraw = 0;
    }
    uint32_t other = surface->unknown_08;
    if (other != 0) {
        CALL_STD(FIELD(uint32_t, FIELD(uint32_t, other, 0), 8), other);
        surface->unknown_08 = 0;
    }

    uint8_t *text = (uint8_t *)FIELD(uint32_t, self, 0x48);
    uint32_t limit = String_NoPosition;
    if (text != 0 && text[-1] != 0 && text[-1] != 0xff) {
        const uint8_t *p = text;
        CALL(String_Tidy, self + 0x44, 1);
        while (*p) p++;
        CALL(String_AssignN, self + 0x44, text, (uint32_t)(p - text));
    }

    uint32_t length = FIELD(uint32_t, self, 0x4c);
    uint32_t cut = length < limit ? length : limit;
    if (cut != 0) {
        uint8_t *base = (uint8_t *)FIELD(uint32_t, self, 0x48);
        CALL(Mem_MoveBytes, base, base + cut, length - cut);
        uint32_t newlen = FIELD(uint32_t, self, 0x4c) - cut;
        if ((CALL(String_Reserve, self + 0x44, newlen, 0) & 0xff) != 0) {
            uint32_t buffer = FIELD(uint32_t, self, 0x48);
            FIELD(uint32_t, self, 0x4c) = newlen;
            FIELD(uint8_t, (uint8_t *)buffer, newlen) = 0;
        }
    }

    surface->width = 0;
    surface->height = 0;
    surface->format = 0;
    surface->palette_picture = 0;
    surface->ready = 0;
    return 0;
}
