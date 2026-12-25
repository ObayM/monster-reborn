#include "../decomp.h"

/* sets up a color-conversion context: stores the source format, converts it, and keeps the result pixel format id */
GAME_FN(0x4ac140, THISCALL, uint32_t, ColorCtx_Init, (uint8_t *self, uint32_t format)) {
    uint32_t result;

    *(uint8_t *)(self + 0x55) = 0;
    *(uint32_t *)(self + 0x58) = format;
    result = CALL(Color_ConvertToPixelFormat, self, format);
    if (result == 0xffffffff) {
        return 0xffffffff;
    }
    *(uint32_t *)(self + 0x64) = result;
    return 0;
}
