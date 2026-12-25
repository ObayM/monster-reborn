/* Text layout drawn to its own surface */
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

/* Draws with a 0 to 255 level through virtual slot 0x14. */
GAME_FN(0x45ad70, THISCALL, uint32_t, Surface_DrawLevel14,
        (Surface *self, uint32_t a, uint32_t b, uint32_t c, uint32_t level,
         uint32_t d, uint32_t e, uint32_t f)) {
    uint32_t shade = level & 0xff;
    uint32_t shade_rgb = (shade << 16) | (shade << 8) | shade;
    uint32_t inverse = 0xff - shade;
    uint32_t inverse_rgb = (inverse << 16) | (inverse << 8) | inverse;

    return CALL_THIS(*(uint32_t *)(self->vtbl + 0x14), self,
                     a, b, c, inverse_rgb, shade_rgb, d, e, f);
}

/* Draws through virtual slot 0x1c with a 0-255 level expanded to an RGB shade and its inverse. */
GAME_FN(0x45add0, THISCALL, uint32_t, Surface_DrawLevel1C,
        (Surface *self, uint32_t a, uint32_t b, uint32_t c, uint32_t level,
         uint32_t d, uint32_t e, uint32_t f)) {
    uint32_t shade = level & 0xff;
    uint32_t shade_rgb = (shade << 16) | (shade << 8) | shade;
    uint32_t inverse = 0xff - shade;
    uint32_t inverse_rgb = (inverse << 16) | (inverse << 8) | inverse;

    return CALL_THIS(*(uint32_t *)(self->vtbl + 0x1c), self,
                     a, b, c, inverse_rgb, shade_rgb, d, e, f);
}

/* Draws through virtual slot 0x24 with a 0-255 level expanded to an RGB shade and its inverse. */
GAME_FN(0x45ae30, THISCALL, uint32_t, Surface_DrawLevel24,
        (Surface *self, uint32_t a, uint32_t b, uint32_t c, uint32_t level,
         uint32_t d, uint32_t e, uint32_t f)) {
    uint32_t shade = level & 0xff;
    uint32_t shade_rgb = (shade << 16) | (shade << 8) | shade;
    uint32_t inverse = 0xff - shade;
    uint32_t inverse_rgb = (inverse << 16) | (inverse << 8) | inverse;

    return CALL_THIS(*(uint32_t *)(self->vtbl + 0x24), self,
                     a, b, c, inverse_rgb, shade_rgb, d, e, f);
}

/* Destructor: sets the vtable, destroys the font member, then calls the base destructor. */
GAME_FN(0x45b380, THISCALL, uint32_t, TextImage_Destruct, (CanvasRef *self)) {
    self->vtbl = ADDR(TextImage_Vtable);
    CALL(Font_Destruct, &FIELD(Font, self, 0xc));
    return CALL(CanvasRef_Destruct, self);
}

GAME_DELETE(0x45b3e0, TextImage_Delete, TextImage_Destruct)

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

/* copies a part's picture to the surface at 0x3cc */
GAME_FN(0x45b570, THISCALL, uint32_t, TextBox_DrawPart, (TextBox *self, uint8_t *part, uint32_t x, uint32_t y))
{
    return CALL_THIS(part[0x20] ? AT_Surface_BlitConvert : AT_Surface_CopyKeyed, &self->surface,
                     FIELD(uint32_t, part, 0), FIELD(uint32_t, part, 0x14) + x, FIELD(uint32_t, part, 0x18) + y,
                     part + 4, 0, 0);
}

GAME_FN(0x47b6d0, THISCALL, uint32_t, TextBox_GetSurface, (TextBox *self)) {
    return (uint32_t)&self->surface;
}

/* creates the box's drawing surface, whose pixels are kept for restoring */
GAME_FN(0x47b6e0, THISCALL, uint32_t, TextBox_CreateSurface, (TextBox *self, uint32_t width, uint32_t height)) {
    uint32_t result = VCALL(&self->surface, SURFACE_CREATE_CLEARED, width, height, 0);
    self->surface.keep_pixels = 1;
    return result;
}

GAME_DELETE(0x47b710, TextBox_Delete, TextBox_Destruct)

/* destructor: destroys member at +0x3cc, then runs the base cleanup on this */
GAME_FN(0x47b730, THISCALL, uint32_t, TextBox_Destruct, (TextBox *self)) {
    CALL(Surface_Destruct, &self->surface);
    return CALL(TextLayout_Destruct, self);
}
