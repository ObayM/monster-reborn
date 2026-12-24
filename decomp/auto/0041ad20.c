#include "../decomp.h"

/* forwards a surface blit-convert call with unchanged this pointer */
GAME_FN(0x41ad20, THISCALL, uint32_t, Surface_BlitConvertThunk_41ad20,
        (uint8_t *self, uint8_t *src, int32_t x, int32_t y, uint32_t srcRect, uint32_t sizePtr, uint32_t clipRect)) {
    return CALL_THIS(0x4ad9c0, self, src, x, y, srcRect, sizePtr, clipRect);
}
