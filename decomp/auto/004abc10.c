#include "../types/display.h"
#include "../pictures.h"
#include "../pixels.h"

/* makes the main surface, w by h: on the screen directly, or as a bitmap of the kind the settings ask for. 0 if it worked */
GAME_FN(0x4abc10, THISCALL, uint32_t, Surface_Create, (Surface *self, int w, int h, uint8_t bitmap, uint8_t direct))
{
    CALL_THIS(VIRTUAL(self, SURFACE_RELEASE), self);
    if (!w || !h) return 1;

    uint32_t kind = ((Display *)(uintptr_t)CALL(ThreadTable_GetDisplay))->primary.format;
    if (!bitmap) {
        if (kind == PIXELS_PALETTE && !direct) return CALL(Surface_CreateBuffer, self, w, h, 4);
        if (direct) self->direct_to_screen = 1;
        uint32_t desc[27] = { 0x6c, 7, h, w };  /* DDSURFACEDESC: size, CAPS|HEIGHT|WIDTH, height, width */
        desc[26] = self->system_memory ? 0x840 : 0x40;
        self->width = w;
        self->height = h;
        if (CALL_CDECL(0x4a8d80) == 24 && (desc[2] & 1)) desc[2]++;  /* 24-bit screens want an even height */
        Display *display = (Display *)(uintptr_t)CALL(ThreadTable_GetDisplay);
        if (!display->ddraw.com) return 1;
        if (CALL_STD(VIRTUAL(display->ddraw.com, 0x18), display->ddraw.com, desc, &self->ddraw, 0)) return 2;
        CALL(Surface_InitFromDirectDraw, self);
    } else {
        Display *display = (Display *)(uintptr_t)CALL(ThreadTable_GetDisplay);
        switch (display->primary.format) {
        case PIXELS_565:                    return CALL(Surface_CreateBuffer, self, w, h, PIXELS_ALPHA565);
        case PIXELS_PALETTE: case PIXELS_555: return CALL(Surface_CreateBuffer, self, w, h, PIXELS_ALPHA555);
        case PIXELS_RGB24: case PIXELS_RGB32: return CALL(Surface_CreateBuffer, self, w, h, PIXELS_RGBA32);
        case PIXELS_BGR24: case PIXELS_BGR32: return CALL(Surface_CreateBuffer, self, w, h, PIXELS_BGRA32);
        }
    }
    CALL(Surface_FillRect, self, 0);
    self->has_alpha = bitmap;
    return 0;
}
