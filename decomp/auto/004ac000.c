#include "../types/surface.h"

/* locks the DirectDraw surface (retrying while lost), caches pointer/pitch/rect, then unlocks it */
GAME_FN(0x4ac000, THISCALL, uint32_t, Surface_InitFromDirectDraw, (Surface *self)) {
    uint32_t desc[27];  /* a DDSURFACEDESC, dwSize first */
    uint32_t rect[4];
    uint32_t ddraw;
    uint32_t result;
    int i;

    ddraw = CALL(Surface_GetDirectDraw, self);
    self->format = CALL(Surface_GetPixelFormatType, ddraw);

    for (i = 1; i < 27; i++) desc[i] = 0;
    desc[0] = 0x6c;

    ddraw = CALL(Surface_GetDirectDraw, self);
    result = CALL_STD(FIELD(uint32_t, FIELD(uint32_t, ddraw, 0), 0x64), ddraw, 0, desc, 0, 0);
    while (result == 0x8876021c) {
        ddraw = CALL(Surface_GetDirectDraw, self);
        result = CALL_STD(FIELD(uint32_t, FIELD(uint32_t, ddraw, 0), 0x64), ddraw, 0, desc, 0, 0);
    }
    if (result != 0) {
        self->ready = 0;
        return 1;
    }

    WIN32(SetRect, rect, 0, 0, self->width, self->height);

    self->pixels = (uint8_t *)desc[9];
    self->pitch = desc[4];
    self->ready = 1;
    self->clip_left = rect[0];
    self->unknown_2c = 0;
    self->clip_top = rect[1];
    self->clip_right = rect[2];
    self->clip_bottom = rect[3];

    ddraw = CALL(Surface_GetDirectDraw, self);
    CALL_STD(FIELD(uint32_t, FIELD(uint32_t, ddraw, 0), 0x80), ddraw, 0);
    return 0;
}
