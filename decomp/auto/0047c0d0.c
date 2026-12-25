#include "../decomp.h"

/* draws one piece of text into a temporary image and blits it onto the surface at this+0x3d4, then tears the temporaries down */
GAME_FN(0x47c0d0, THISCALL, uint32_t, JapaneseTextBox_DrawPart, (uint8_t *self, uint32_t source, uint32_t text, uint32_t *point)) {
    uint32_t image[0x64 / 4];
    uint8_t *imageBytes = (uint8_t *)image;

    CALL(TextImage_Init, image);
    CALL(Text_ApplyStyle, self, imageBytes + 0xc, source, &text);
    CALL(TextImage_Draw, image);

    CALL(Blit_DispatchByMode, self + 0x3d4, image, point[0], point[1], 0, 0, 0);

    image[0] = ADDR(TextImage_Vtable);

    CALL(Font_Destruct, imageBytes + 0xc);
    return CALL(CanvasRef_Destruct, image);
}
