#include "../types/canvas.h"
#include "../types/font.h"
#include "../types/surface.h"

typedef struct TextImage {
    CanvasRef image;
    Font font;
    int32_t x;
    int32_t y;
    uint8_t vertical;
} TextImage;
_Static_assert(sizeof(TextImage) == 0x64, "TextImage");

/* the address of a row of pixels */
/* the address of a row of pixels */
static inline uint32_t RowStart(Canvas *canvas, int32_t row)
{
    uint32_t bounds = CALL(Canvas_GetBounds, canvas);
    uint32_t pixels = CALL(Canvas_GetPixels, canvas);
    return pixels + FIELD(uint32_t, bounds, 8) * row * 4;
}

/* blends image over top, the result goes into image */
static inline void BlendPixel(uint32_t *image, uint32_t *top)
{
    uint32_t over = *image;
    uint32_t under = *top;
    uint32_t over_alpha = over >> 24;
    int32_t under_part = (int32_t)(under >> 24) * (int32_t)(0xff - over_alpha) / 255;
    uint32_t alpha = under_part + over_alpha;
    if (alpha == 0)
        return;
    if (under_part == 0) {
        *top = over;
        return;
    }
    uint32_t red = (((under & 0xff0000) * under_part + (over & 0xff0000) * over_alpha) / alpha) & 0xff0000;
    uint32_t green = (((under & 0xff00) * under_part + (over & 0xff00) * over_alpha) / alpha) & 0xff00;
    uint32_t blue = ((under & 0xff) * under_part + (over & 0xff) * over_alpha) / alpha;
    *image = red + green + blue + (alpha << 24);
}

/* Renders the text at twice the size, shrinks it for smooth edges, and draws it rotated onto the canvas. */
GAME_FN(0x562140, THISCALL, uint32_t, TextImage_DrawDown2x, (TextImage *self))
{
    uint32_t canvas_width, canvas_height;
    int32_t width, height, big_width, big_height;
    uint32_t old_quality, old_color2, old_color1;
    int32_t old_height, old_line_height, old_offset_x, old_offset_y;
    CanvasRef big, small;
    TextImage copy;
    uint32_t dc;

    CALL(Font_Measure, &self->font, &width, &height);
    if (width == 0 || height == 0) {
        height = 1;
        width = 1;
    }

    if ((CALL(Canvas_IsLoaded, self->image.canvas) & 0xff) == 0) {
        if (VCALL(self, SURFACE_CREATE_CLEARED, height, width, 0) != 0)
            return 1;
    } else {
        VCALL(self, SURFACE_GET_SIZE, &width, &height);
    }

    old_color2 = self->font.color2;
    old_color1 = self->font.color1;
    CALL(Font_SetShadowColor, &self->font, 0xffffffff);
    CALL(Font_SetColor, &self->font, 0xffffff);
    old_quality = self->font.quality;
    CALL(Font_SetQuality, &self->font, 4);
    old_height = self->font.height;
    old_line_height = self->font.line_height;
    CALL(Font_SetHeight, &self->font, old_height * 2);
    CALL(Font_SetLineHeight, &self->font, old_line_height * 2);

    CALL(CanvasRef_Construct, &big);
    CALL(Canvas_SetUseDib, big.canvas, 1);
    CALL(Font_Measure, &self->font, &big_width, &big_height);
    if (big_width == 0 || big_height == 0) {
        big_height = 1;
        big_width = 1;
    }
    if (CALL(Canvas_CreateCleared, big.canvas, big_width, big_height) != 0) {
        CALL(CanvasRef_Destruct, &big);
        return 2;
    }

    dc = CALL(Canvas_GetDC, big.canvas);
    CALL(Font_DrawText, &self->font, dc, self->x * 2, self->y * 2);

    /* the offsets are swapped for the turned text */
    /* the offsets are swapped for the turned text */
    old_offset_x = self->font.offset_x;
    old_offset_y = self->font.offset_y;
    CALL(Font_SetOffset, &self->font, old_offset_y, -old_offset_x);

    CALL(CanvasRef_Construct, &small);
    CALL(Canvas_SetUseDib, small.canvas, 1);
    if (CALL(Canvas_CreateCleared, small.canvas, width, height) != 0) {
        CALL(CanvasRef_Destruct, &small);
        CALL(CanvasRef_Destruct, &big);
        return 2;
    }

    big_width >>= 1;
    big_height >>= 1;
    if (big_width < width)
        width = big_width;
    if (big_height < height)
        height = big_height;

    uint32_t color = ((old_color2 >> 16) & 0xff) + ((old_color2 & 0xff) << 16) + (old_color2 & 0xff00);
    for (int32_t row = 0; height > 0 && row < height; row++) {
        uint32_t out_bounds = CALL(Canvas_GetBounds, small.canvas);
        uint32_t out_pixels = CALL(Canvas_GetPixels, small.canvas);
        uint32_t out = out_pixels + FIELD(uint32_t, out_bounds, 8) * row * 4;
        uint32_t top_bounds = CALL(Canvas_GetBounds, big.canvas);
        uint32_t top_pixels = CALL(Canvas_GetPixels, big.canvas);
        uint32_t top = top_pixels + FIELD(uint32_t, top_bounds, 8) * row * 8;
        uint32_t below_bounds = CALL(Canvas_GetBounds, big.canvas);
        uint32_t below = top + FIELD(uint32_t, below_bounds, 8) * 4;
        for (int32_t col = 0; col < width; col++) {
            uint32_t sum = *(uint32_t *)(below + 4) & 0xff;
            sum += *(uint32_t *)(top + 4) & 0xff;
            sum += *(uint32_t *)below & 0xff;
            sum += *(uint32_t *)top & 0xff;
            *(uint32_t *)out = ((sum & 0x3fc) << 22) + color;
            below += 8;
            top += 8;
            out += 4;
        }
    }
    CALL(Font_SetHeight, &self->font, old_height);
    CALL(Font_SetLineHeight, &self->font, old_line_height);

    if (old_color1 != 0xffffffff) {
        CALL(TextImage_Init, &copy);
        CALL(String_AssignSub, &copy.font.text, &self->font.text, 0, String_NoPosition);

        copy.font.quality = self->font.quality;
        copy.font.color2 = self->font.color2;
        copy.font.color1 = self->font.color1;
        copy.font.back_color = self->font.back_color;
        copy.font.height = self->font.height;

        CALL(String_AssignSub, &copy.font.face, &self->font.face, 0, String_NoPosition);

        copy.font.line_height = self->font.line_height;
        copy.font.weight = self->font.weight;
        copy.font.italic = self->font.italic;
        copy.font.underline = self->font.underline;
        copy.font.offset_x = self->font.offset_x;
        copy.font.strikeout = self->font.strikeout;
        copy.font.offset_y = self->font.offset_y;

        CALL(Font_SetColor, &copy.font, old_color1);
        CALL(Font_SetShadowColor, &copy.font, 0xffffffff);

        copy.y = copy.font.offset_y;
        copy.x = copy.font.offset_x;

        CALL(TextImage_Draw2x, &copy);

        for (int32_t row = 0; height > 0 && row < height; row++) {
            uint32_t out = RowStart(small.canvas, row);
            uint32_t over = RowStart(copy.image.canvas, row);
            for (int32_t col = 0; col < width; col++) {
                BlendPixel((uint32_t *)out, (uint32_t *)over);
                out += 4;
                over += 4;
            }
        }

        copy.image.vtbl = ADDR(TextImage_Vtable);
        CALL(Font_Destruct, &copy.font);
        CALL(CanvasRef_Destruct, &copy.image);
    }

    CALL(Font_SetQuality, &self->font, old_quality);
    CALL(Font_SetColor, &self->font, old_color2);
    CALL(Font_SetShadowColor, &self->font, old_color1);

    VCALL(self, SURFACE_GET_SIZE, &canvas_width, &canvas_height);

    /* rows become columns, the last column first */
    for (int32_t row = 0; height > 0 && row < height; row++) {
        uint32_t to = CALL(Canvas_GetPixels, self->image.canvas) + (canvas_width - row) * 4 - 4;
        uint32_t from = RowStart(small.canvas, row);
        for (int32_t col = 0; col < width; col++) {
            *(uint32_t *)to = *(uint32_t *)from;
            from += 4;
            to += canvas_width * 4;
        }
    }

    CALL(Font_SetOffset, &self->font, old_offset_x, old_offset_y);

    *(uint8_t *)VCALL(self->image.canvas, 0x90) = 1;

    CALL(CanvasRef_Destruct, &small);
    CALL(CanvasRef_Destruct, &big);
    return 0;
}
