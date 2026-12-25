#include "../types/surface.h"

/* lets go of the cached DC through the DirectDraw object (vtable slot 0x68); clears it only on success */
GAME_FN(0x4ab9d0, THISCALL, void, Surface_ReleaseDC, (Surface *surface)) {
    uint32_t *ddraw;
    uint32_t dc;
    if (surface->dib != 0) {
        return;
    }
    dc = surface->dc;
    if (dc == 0) {
        return;
    }
    ddraw = (uint32_t *)surface->ddraw;
    if (ddraw == NULL) {
        return;
    }
    if (CALL_STD(((uint32_t *)*ddraw)[0x68 / 4], ddraw, dc) == 0) {
        surface->dc = 0;
    }
}
