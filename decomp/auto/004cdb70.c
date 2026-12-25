#include "../decomp.h"

/* the one way of mixing two surfaces that isn't there */
GAME_FN(0x4cdb70, THISCALL, uint32_t, Surface_MixNothing,
    (uint8_t *self, uint32_t src, int x, int y, uint32_t level, void *part, void *size, void *clip)) {
    return 0;
}
