#include "../types/surface.h"

GAME_FN(0x41ac60, THISCALL, uint32_t, Surface_DrawMixed,
        (Surface *self, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4,
         uint32_t a5, uint32_t a6, uint32_t a7)) {
    return VCALL(self, SURFACE_MIX_ALPHA, a1, a2, a3, a4, a5, a6, a7);
}
