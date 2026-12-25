#include "../pixels.h"
#include "../types/surface.h"

/* allocates a surface's pixel buffer for the given width, height and format and marks it ready */
GAME_FN(0x4aba00, THISCALL, uint32_t, Surface_CreateBuffer,
        (Surface *surface, int32_t width, int32_t height, int32_t format))
{
    uint32_t rect[4];
    uint32_t header[11];
    uint32_t pixels = 0;
    uint32_t pitch = 0;
    uint32_t w;
    uint32_t screen_dc;
    int i;

    surface->width = width;
    surface->height = height;
    WIN32(SetRect, rect, 0, 0, width, height);

    switch (format) {
    case PIXELS_555:
        if (surface->use_dib == 0) {
            pixels = CALL(Mem_Alloc,
                (uint32_t)surface->height * (uint32_t)surface->width * 2u);
            pitch = (uint32_t)surface->width << 1;
        } else {
            for (i = 0; i < 11; i++) {
                header[i] = 0;
            }
            w = (uint32_t)surface->width;
            header[0] = 0x28;
            header[1] = w;
            FIELD(uint16_t, header, 0xc) = 1;
            header[2] = 0u - w;
            FIELD(uint16_t, header, 0xe) = 0x10;
            header[4] = 0;

            screen_dc = WIN32(GetDC, 0);
            surface->dib = WIN32(CreateDIBSection,
                screen_dc, header, 0, &width, 0, 0);
            WIN32(ReleaseDC, 0, screen_dc);
            if (surface->dib == 0) {
                return 1;
            }
            surface->dc = WIN32(CreateCompatibleDC, 0);
            WIN32(SelectObject, surface->dc, surface->dib);
            pitch = (uint32_t)surface->width << 1;
            pixels = (uint32_t)width;
        }
        break;

    case PIXELS_ALPHA565:
    case PIXELS_ALPHA555:
    case PIXELS_RGBA32:
    case PIXELS_BGRA32:
        pixels = CALL(Mem_Alloc,
            (uint32_t)surface->height * (uint32_t)surface->width * 4u);
        pitch = (uint32_t)surface->width << 2;
        break;

    default:
        return 1;
    }

    surface->pixels = (uint8_t *)pixels;
    surface->pitch = pitch;
    surface->clip_left = rect[0];
    surface->clip_top = rect[1];
    surface->clip_right = rect[2];
    surface->clip_bottom = rect[3];

    surface->ready = 1;
    surface->unknown_2c = 0;
    surface->has_alpha = (format >= PIXELS_ALPHA565);
    surface->format = format;
    surface->unknown_2c = (uint32_t)format;
    surface->owns_pixels = 1;
    CALL(Surface_FillRect, surface, 0);
    return 0;
}
