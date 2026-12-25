#include "../pixels.h"
#include "../types/surface.h"

/* full alpha draws plain, otherwise keyed or alpha drawing depending on the source */
GAME_FN(0x41ab90, THISCALL, uint32_t, Surface_DrawFaded,
        (Surface *self, Surface *source, uint32_t x, uint32_t y, int32_t alpha, uint32_t arg5, uint32_t arg6, uint32_t arg7)) {
    if (alpha >= 0xff)
        return VCALL(self, 0x4c, source, x, y, arg5, arg6, arg7);
    uint32_t has_alpha = VCALL(source, SURFACE_HAS_ALPHA) & 0xff;
    uint32_t self_vtbl = FIELD(uint32_t, self, 0);
    if (has_alpha == 0)
        return CALL_THIS(FIELD(uint32_t, self_vtbl, 0x10), self, source, x, y, alpha, arg5, arg6, arg7);
    return CALL_THIS(FIELD(uint32_t, self_vtbl, 0x20), self, source, x, y, alpha, arg5, arg6, arg7);
}
