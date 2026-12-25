#include "../types/canvas.h"
#include "../types/font.h"
#include "../types/text_layout.h"

/* Draws one line in a font small enough to fit. */
GAME_FN(0x45ac20, THISCALL, uint32_t, TextBox_DrawShrunk,
        (TextBox *self, TextStyle *style, uint32_t text, uint32_t *rect)) {
    uint32_t image[25];
    Font *font = (Font *)&image[3];
    int32_t w, h;

    CALL(TextImage_Init, image);
    CALL(TextLayout_SetUpFont, self, font, style, &text);

    uint32_t size = style->size;
    image[22] = 1;
    image[23] = 0;

    do {
        CALL(Font_SetHeight, font, size);
        CALL(Font_Measure, font, &w, &h);
        size--;
    } while (w >= style->width);

    CALL(TextImage_SetVertical, image, self->layout.vertical);
    CALL(TextImage_Draw, image);
    CALL(Blit_DispatchByMode, &self->surface, image, rect[0], rect[1], 0, 0, 0);
    CALL(Canvas_GetSize, image[2], &w, &h);

    rect[2] = rect[0] + (uint32_t)w;
    rect[3] = (uint32_t)h + rect[1];
    image[0] = ADDR(TextImage_Vtable);

    CALL(Font_Destruct, font);
    return CALL(CanvasRef_Destruct, (CanvasRef *)image);
}
