#include "../types/surface.h"

/* forwards six arguments to the mix with the surface's own alpha */
GAME_FN(0x41ae00, THISCALL, uint32_t, Surface_DrawOwnAlpha,
        (Surface *self, uint32_t a1, uint32_t a2, uint32_t a3,
         uint32_t a4, uint32_t a5, uint32_t a6)) {
    return VCALL(self, SURFACE_MIX_OWN_ALPHA, a1, a2, a3, a4, a5, a6);
}
