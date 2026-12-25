#include "../decomp.h"

/* forwards a surface blit-convert call with unchanged this pointer */
GAME_FN(0x41ad20, THISCALL, uint32_t, Surface_BlitConvertThunk,
        (uint8_t *self, uint8_t *src, int32_t x, int32_t y, uint32_t srcRect, uint32_t sizePtr, uint32_t clipRect)) {
    return CALL(Surface_BlitConvert, self, src, x, y, srcRect, sizePtr, clipRect);
}
