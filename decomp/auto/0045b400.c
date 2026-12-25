#include "../types/font.h"
#include "../types/text_layout.h"

/* draws the text with the largest fitting font size and writes the covered right/bottom edges into rect */
GAME_FN(0x45b400, THISCALL, uint32_t, TextBox_DrawFitted, (TextBox *self, TextStyle *style, String *text, uint32_t *rect))
{
    uint32_t frame[32];
    uint32_t image = (uint32_t)&frame[5];
    Font *font = (Font *)&frame[8];
    uint32_t *measured_width = &frame[3];
    uint32_t *measured_height = &frame[4];
    const char *str;
    int32_t font_size;

    CALL(TextImage_Init, image);
    str = String_Text(text);
    CALL(TextLayout_SetUpFont, self, font, style, str);
    frame[28] = 0;
    font_size = style->size;
    frame[27] = 1;
    CALL(Font_SetHeight, font, font_size);
    CALL(Font_Measure, font, measured_width, measured_height);
    for (;;) {
        font_size--;
        if (font_size == 1)
            break;
        if ((int32_t)frame[3] < style->width)
            break;
        CALL(Font_SetHeight, font, font_size);
        CALL(Font_Measure, font, measured_width, measured_height);
    }
    CALL(TextImage_SetVertical, image, self->layout.vertical);
    CALL(TextImage_Draw, image);
    CALL(Blit_DispatchByMode, &self->surface, image, rect[0], rect[1], 0, 0, 0);
    CALL(Canvas_GetSize, frame[7], measured_width, measured_height);
    rect[2] = rect[0] + frame[3];
    rect[3] = rect[1] + frame[4];
    frame[5] = ADDR(TextImage_Vtable);
    CALL(Font_Destruct, font);
    return CALL(CanvasRef_Destruct, image);
}
