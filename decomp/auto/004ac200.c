#include "../types/surface.h"

/* Locks the DirectDraw surface (retrying while surface is lost) and caches lpSurface and lPitch */
GAME_FN(0x4ac200, THISCALL, uint32_t, Surface_Lock, (Surface *self)) {
    uint32_t desc[27];      /* DDSURFACEDESC as ddraw wants it: dwSize, then lPitch at [4] and lpSurface at [9] */
    uint32_t ddraw;
    uint32_t vtable;
    uint32_t result;
    int i;

    if (self->ready != 0 && self->system_memory != 0) {
        return 0;
    }
    if (CALL(Surface_GetDirectDraw, self) == 0) {
        return 1;
    }
    for (i = 1; i < 27; i++) {
        desc[i] = 0;
    }
    desc[0] = 0x6c;
    ddraw = CALL(Surface_GetDirectDraw, self);
    vtable = *(uint32_t *)ddraw;
    result = CALL_STD(*(uint32_t *)(vtable + 0x64), ddraw, 0, desc, 0, 0);
    while (result == 0x8876021c) {
        ddraw = CALL(Surface_GetDirectDraw, self);
        vtable = *(uint32_t *)ddraw;
        result = CALL_STD(*(uint32_t *)(vtable + 0x64), ddraw, 0, desc, 0, 0);
    }
    if (result != 0) {
        return 1;
    }
    self->locked = 1;
    self->pixels = (uint8_t *)desc[9];
    self->pitch = desc[4];
    return 0;
}
