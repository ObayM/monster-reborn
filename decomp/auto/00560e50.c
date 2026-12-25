#include "../decomp.h"

/* Sets up the text image: a canvas reference plus a font, and the vertical flag cleared. */
GAME_FN(0x560e50, THISCALL, uint32_t, TextImage_Init, (uint32_t *self)) {
    CALL(CanvasRef_Construct, self);
    CALL(Font_Construct, (uint32_t)((uint8_t *)self + 0xc));
    FIELD(uint32_t, self, 0x0) = ADDR(TextImage_Vtable);
    FIELD(uint32_t, self, 0x58) = 0;
    FIELD(uint32_t, self, 0x5c) = 0;
    FIELD(uint8_t, self, 0x60) = 0;   /* the flag TextImage_SetVertical writes */
    CALL(Canvas_SetUseDib, FIELD(uint32_t, self, 0x8), 1);
    return (uint32_t)self;
}
