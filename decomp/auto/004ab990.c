#include "../types/surface.h"

/* returns the cached DC, fetching it from the DirectDraw object (vtable slot 0x44) if not yet loaded */
GAME_FN(0x4ab990, THISCALL, uint32_t, Surface_GetDC, (Surface *surface)) {
    uint32_t *ddraw;
    if (surface->dib != 0) {
        return surface->dc;
    }
    if (surface->dc != 0) {
        return 0;
    }
    ddraw = (uint32_t *)surface->ddraw;
    if (ddraw == NULL) {
        return 0;
    }
    if (CALL_STD(((uint32_t *)*ddraw)[0x44 / 4], ddraw, &surface->dc) != 0) {
        return 0;
    }
    return surface->dc;
}
