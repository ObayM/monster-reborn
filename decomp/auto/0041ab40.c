#include "../pixels.h"
#include "../types/surface.h"

/* Uses the source's own alpha if it has any, the color key if not. */
GAME_FN(0x41ab40, THISCALL, uint32_t, Surface_DrawAuto,
        (Surface *self, Surface *source, uint32_t arg2, uint32_t arg3,
         uint32_t arg4, uint32_t arg5, uint32_t arg6)) {
    uint32_t has_alpha = VCALL(source, SURFACE_HAS_ALPHA);
    if ((uint8_t)has_alpha == 0)
        return VCALL(self, SURFACE_COPY_KEYED, source, arg2, arg3, arg4, arg5, arg6);
    return VCALL(self, 0x28, source, arg2, arg3, arg4, arg5, arg6);
}
