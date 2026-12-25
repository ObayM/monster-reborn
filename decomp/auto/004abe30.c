#include "../pictures.h"
#include "../types/surface.h"

/* fills a DirectDraw surface description and asks the display's DirectDraw to create the primary surface in self, then records its size */
GAME_FN(0x4abe30, THISCALL, uint32_t, Surface_CreatePrimary, (Surface *self, char *flag, uint32_t width, uint32_t height)) {
    uint32_t desc[27];
    uint32_t *ddraw;
    uint32_t i;

    CALL_THIS(VIRTUAL(self, SURFACE_RELEASE), self);
    CALL_THIS(VIRTUAL(self, SURFACE_RESET_KEY_COLOR), self);
    ddraw = (uint32_t *)FIELD(uint32_t, CALL(ThreadTable_GetDisplay), 8);
    if (ddraw == NULL) {
        return 1;
    }
    if ((uint8_t)CALL(Display_IsFullscreen, CALL(ThreadTable_GetDisplay)) == 0) {
        *flag = 0;
    }
    for (;;) {
        for (i = 0; i < 27; i++) desc[i] = 0;
        desc[0] = 0x6c;
        if (*flag != 0) {
            desc[1] = 0x21;
            desc[26] = 0x218;
            desc[5] = 1;
        } else {
            desc[1] = 1;
            desc[26] = 0x200;
        }
        if (CALL_STD(VIRTUAL(ddraw, 0x18), ddraw, desc, &self->ddraw, 0) == 0) {
            break;
        }
        if (*flag == 0) {
            return 1;
        }
        *flag = 0;
    }
    if (width != 0 && height != 0) {
        self->width = width;
        self->height = height;
    } else {
        CALL(Display_GetSize, CALL(ThreadTable_GetDisplay), &self->width, &self->height);
    }
    CALL(Surface_InitFromDirectDraw, self);
    if (self->format == PIXELS_PALETTE) {
        self->direct_to_screen = 1;
    }
    return 0;
}
