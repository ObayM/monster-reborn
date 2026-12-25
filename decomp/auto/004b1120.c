#include "../decomp.h"

/* Stores a 555 color with its alpha set to opaque. Reads the color first, in case src aliases self. */
GAME_FN(0x4b1120, THISCALL, void *, Pixel16A_SetOpaque, (uint8_t *self, const uint16_t *src)) {
    uint16_t color = *src;
    self[2] = 0x0f;
    *(uint16_t *)self = color;
    return self;
}
