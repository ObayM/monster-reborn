#include "../types/canvas.h"
#include "../types/font.h"

/* a text image: a canvas reference, the font to draw with, and the vertical flag TextImage_SetVertical writes */
typedef struct TextImage {
    CanvasRef canvas_ref;   /* 0x00 */
    Font font;              /* 0x0c */
    uint32_t unknown_58;    /* 0x58 */
    uint32_t unknown_5c;    /* 0x5c */
    uint8_t vertical;       /* 0x60 */
} TextImage;

/* Sets up the text image: a canvas reference plus a font, and the vertical flag cleared. */
GAME_FN(0x560e50, THISCALL, uint32_t, TextImage_Init, (TextImage *self)) {
    CALL(CanvasRef_Construct, &self->canvas_ref);
    CALL(Font_Construct, &self->font);
    self->canvas_ref.vtbl = ADDR(TextImage_Vtable);
    self->unknown_58 = 0;
    self->unknown_5c = 0;
    self->vertical = 0;
    CALL(Canvas_SetUseDib, self->canvas_ref.canvas, 1);
    return (uint32_t)self;
}
