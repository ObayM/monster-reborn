#include "../types/canvas.h"

/* spreads mode into a three-byte shade, asks obj for its opacity and fades obj onto self with it */
GAME_FN(0x498060, FASTCALL, uint32_t, Canvas_DrawFaded, (uint32_t self, uint32_t edx_in, uint32_t obj, uint32_t arg2, uint32_t arg3, uint32_t mode, uint32_t arg5, uint32_t arg6, uint32_t arg7)) {
    if (mode == 0)
        return 0;

    if (mode == 0x100)
        return VCALL(self, CANVAS_DRAW_AUTO, obj, arg2, arg3, arg5, arg6, arg7);

    uint32_t shade = ((mode << 8) | mode) << 8 | mode;
    uint32_t complement = 0x00ffffffu - shade;

    uint32_t opacity = CALL_FAST(FIELD(uint32_t, FIELD(uint32_t, obj, 0), 0x40), obj, edx_in);

    if ((opacity & 0xff) == 0)
        return VCALL(self, CANVAS_DRAW_MIX_KEYED, obj, arg2, arg3, complement, shade, arg5, arg6, arg7);

    return VCALL(self, CANVAS_DRAW_ALPHA_MIX, obj, arg2, arg3, complement, shade, arg5, arg6, arg7);
}
