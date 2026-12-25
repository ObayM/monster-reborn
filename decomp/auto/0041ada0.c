#include "../types/surface.h"

/* forwards seven arguments to the keyed mix method */
GAME_FN(0x41ada0, THISCALL, uint32_t, Surface_DrawKeyed,
        (Surface *self, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6, uint32_t a7)) {
    return VCALL(self, SURFACE_MIX_KEYED, a1, a2, a3, a4, a5, a6, a7);
}
