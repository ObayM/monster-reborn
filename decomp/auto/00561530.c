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

/* Draws the text at double size onto a scratch canvas, then shrinks it onto this one so the edges come out smooth. */
GAME_FN(0x561530, THISCALL, uint32_t, TextImage_DrawAcross2x, (TextImage *image)) {
    int32_t text_width, text_height;
    int32_t small_width, small_height;
    uint32_t old_color2, old_color1, old_quality, old_height, old_line_height;
    CanvasRef big;
    TextImage shadow;
    uint32_t loaded;
    uint32_t result;

    CALL(Font_Measure, &image->font, &text_width, &text_height);
    if (text_width == 0 || text_height == 0) {
        text_height = 1;
        text_width = 1;
    }

    loaded = CALL(Canvas_IsLoaded, image->image.canvas) & 0xff;
    if (loaded == 0) {
        if (VCALL(image, SURFACE_CREATE_CLEARED, text_width, text_height, 0) != 0)
            return 1;
    } else {
        VCALL(image, SURFACE_GET_SIZE, &text_width, &text_height);
    }

    old_color2 = image->font.color2;
    old_color1 = image->font.color1;
    CALL(Font_SetShadowColor, &image->font, 0xffffffff);
    CALL(Font_SetColor, &image->font, 0xffffff);
    old_quality = image->font.quality;
    CALL(Font_SetQuality, &image->font, 4);
    old_height = image->font.height;
    old_line_height = image->font.line_height;
    CALL(Font_SetHeight, &image->font, old_height * 2);
    CALL(Font_SetLineHeight, &image->font, old_line_height * 2);

    CALL(CanvasRef_Construct, &big);
    CALL(Canvas_SetUseDib, big.canvas, 1);

    CALL(Font_Measure, &image->font, &small_width, &small_height);
    if (small_width == 0 || small_height == 0) {
        small_height = 1;
        small_width = 1;
    }
    result = CALL(Canvas_CreateCleared, big.canvas, small_width, small_height);
    if (result != 0) {
        CALL(CanvasRef_Destruct, &big);
        return 2;
    }

    result = CALL(Canvas_GetDC, big.canvas);
    CALL(Font_DrawText, &image->font, result, image->x * 2, image->y * 2);

    {
        uint32_t half;
        half = (uint32_t)small_width;
        small_width = (int32_t)((half >> 1) | (half & 0x80000000u));
        half = (uint32_t)small_height;
        small_height = (int32_t)((half >> 1) | (half & 0x80000000u));
    }
    if (small_width < text_width)
        text_width = small_width;
    if (small_height < text_height)
        text_height = small_height;

    {
        uint32_t base_color = ((old_color2 >> 16) & 0xff)
                            + ((old_color2 & 0xff) << 16)
                            + (old_color2 & 0xff00);

        if (text_height > 0) {
            int32_t row;
            for (row = 0; row < text_height; ++row) {
                uint32_t dst_canvas = (uint32_t)image->image.canvas;
                uint32_t dst_bounds = CALL(Canvas_GetBounds, dst_canvas);
                uint32_t dst_base = CALL(Canvas_GetPixels, dst_canvas);
                uint32_t dst_stride = FIELD(uint32_t, (uint8_t *)dst_bounds, 0x8);
                uint32_t src_canvas = (uint32_t)big.canvas;
                uint32_t src_bounds = CALL(Canvas_GetBounds, src_canvas);
                uint32_t src_base = CALL(Canvas_GetPixels, src_canvas);
                uint32_t src_stride = FIELD(uint32_t, (uint8_t *)src_bounds, 0x8);
                uint32_t below_canvas = (uint32_t)big.canvas;
                uint32_t below_bounds = CALL(Canvas_GetBounds, below_canvas);
                uint32_t next_stride = FIELD(uint32_t, (uint8_t *)below_bounds, 0x8);
                uint32_t dst = dst_base + dst_stride * (uint32_t)row * 4u;
                uint32_t src = src_base + src_stride * (uint32_t)row * 8u;
                uint32_t src_below = src + next_stride * 4u;
                int32_t col;

                for (col = 0; col < text_width; ++col) {
                    uint32_t alpha_sum;
                    alpha_sum = *(uint32_t *)(src_below + 4) & 0xff;
                    alpha_sum += *(uint32_t *)(src + 4) & 0xff;
                    alpha_sum += *(uint32_t *)(src_below) & 0xff;
                    alpha_sum += *(uint32_t *)(src) & 0xff;
                    *(uint32_t *)dst = ((alpha_sum & 0x3fc) << 22) + base_color;
                    dst += 4;
                    src += 8;
                    src_below += 8;
                }
            }
        }
    }

    CALL(Font_SetHeight, &image->font, old_height);
    CALL(Font_SetLineHeight, &image->font, old_line_height);

    if (old_color1 != 0xffffffff) {
        CALL(TextImage_Init, &shadow);

        CALL(String_AssignSub, &shadow.font.text, &image->font.text, 0, String_NoPosition);

        shadow.font.quality = image->font.quality;
        shadow.font.color2 = image->font.color2;
        shadow.font.color1 = image->font.color1;
        shadow.font.back_color = image->font.back_color;
        shadow.font.height = image->font.height;
        CALL(String_AssignSub, &shadow.font.face, &image->font.face, 0, String_NoPosition);

        shadow.font.line_height = image->font.line_height;
        shadow.font.weight = image->font.weight;
        shadow.font.italic = image->font.italic;
        shadow.font.underline = image->font.underline;
        shadow.font.strikeout = image->font.strikeout;
        shadow.font.offset_x = image->font.offset_x;
        shadow.font.offset_y = image->font.offset_y;

        CALL(Font_SetColor, &shadow.font, old_color1);
        CALL(Font_SetShadowColor, &shadow.font, 0xffffffff);

        shadow.x = shadow.font.offset_x;
        shadow.y = shadow.font.offset_y;

        CALL(TextImage_Draw2x, &shadow);

        if (text_height > 0) {
            int32_t row;
            for (row = 0; row < text_height; ++row) {
                uint32_t dst_canvas = (uint32_t)image->image.canvas;
                uint32_t dst_bounds = CALL(Canvas_GetBounds, dst_canvas);
                uint32_t dst_base = CALL(Canvas_GetPixels, dst_canvas);
                uint32_t dst_stride = FIELD(uint32_t, (uint8_t *)dst_bounds, 0x8);
                uint32_t dst = dst_base + dst_stride * (uint32_t)row * 4u;
                uint32_t src_canvas = (uint32_t)shadow.image.canvas;
                uint32_t src_bounds = CALL(Canvas_GetBounds, src_canvas);
                uint32_t src_base = CALL(Canvas_GetPixels, src_canvas);
                uint32_t src_stride = FIELD(uint32_t, (uint8_t *)src_bounds, 0x8);
                uint32_t src = src_base + src_stride * (uint32_t)row * 4u;
                int32_t col;

                for (col = 0; col < text_width; ++col) {
                    uint32_t pixel_a = *(uint32_t *)dst;
                    uint32_t pixel_b = *(uint32_t *)src;
                    uint32_t alpha_a = pixel_a >> 24;
                    uint32_t alpha_b = pixel_b >> 24;
                    uint32_t mix_b = (alpha_b * (255 - alpha_a)) / 255;
                    uint32_t denom = mix_b + alpha_a;

                    if (denom != 0) {
                        if (mix_b == 0) {
                            *(uint32_t *)src = pixel_a;
                        } else {
                            uint32_t num;
                            uint32_t out = 0;
                            num = ((pixel_b & 0xff0000) * mix_b) + ((pixel_a & 0xff0000) * alpha_a);
                            out += (num / denom) & 0xff0000;
                            num = ((pixel_b & 0xff00) * mix_b) + ((pixel_a & 0xff00) * alpha_a);
                            out += (num / denom) & 0xff00;
                            num = ((pixel_b & 0xff) * mix_b) + ((pixel_a & 0xff) * alpha_a);
                            out += num / denom;
                            out += denom << 24;
                            *(uint32_t *)dst = out;
                        }
                    }
                    dst += 4;
                    src += 4;
                }
            }
        }

        shadow.image.vtbl = ADDR(TextImage_Vtable);
        CALL(Font_Destruct, &shadow.font);
        CALL(CanvasRef_Destruct, &shadow.image);
    }

    CALL(Font_SetQuality, &image->font, old_quality);
    CALL(Font_SetColor, &image->font, old_color2);
    CALL(Font_SetShadowColor, &image->font, old_color1);

    /* slot 0x90 returns a flag, which is set */
    *(uint8_t *)VCALL(image->image.canvas, 0x90) = 1;
    CALL(CanvasRef_Destruct, &big);
    return 0;
}
