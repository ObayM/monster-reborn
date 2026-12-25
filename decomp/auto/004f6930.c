#include "../decomp.h"

/* Looks up a word in a table indexed by the parameter's high nibble and the current word, then stores it back */
GAME_FN(0x4f6930, THISCALL, uint16_t *, Pixel555_Fade, (uint16_t *self, uint32_t level)) {
    uint16_t *scale = &GAME_VAR(uint16_t, ADDR(Pixel_Scale555));
    uint32_t index = ((level & 0xf0u) << 12) + (uint32_t)*self;
    *self = scale[index];
    return self;
}
