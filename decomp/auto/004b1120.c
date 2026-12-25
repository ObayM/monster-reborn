#include "../decomp.h"

GAME_FN(0x4b1120, THISCALL, void *, Pixel16A_SetOpaque, (uint8_t *self, const uint16_t *src)) {
    uint16_t v = *src;
    self[2] = 0x0f;
    *(uint16_t *)self = v;
    return self;
}
