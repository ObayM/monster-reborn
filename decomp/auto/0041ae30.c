#include "../types/surface.h"

/* forwards four arguments plus three zeroes to the alpha mix method */
GAME_FN(0x41ae30, THISCALL, uint32_t, Surface_DrawAlpha, (Surface *self, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4)) {
    return VCALL(self, SURFACE_MIX_ALPHA, a1, a2, a3, a4, 0, 0, 0);
}
