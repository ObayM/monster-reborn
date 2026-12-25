/* Text over several lines or running down, twice and four times size */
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

/* A text image: the canvas it renders onto, the font it draws with, and where the text goes */
typedef struct DrawAcross4x_TextImage {
    uint32_t vtbl;          /* 0x00 */
    uint32_t unknown_04;    /* 0x04 */
    Canvas *canvas;         /* 0x08 */
    Font font;              /* 0x0c */
    int32_t x;              /* 0x58 */
    int32_t y;              /* 0x5c */
} DrawAcross4x_TextImage;
_Static_assert(offsetof(DrawAcross4x_TextImage, canvas) == 0x08, "TextImage.canvas");
_Static_assert(offsetof(DrawAcross4x_TextImage, font) == 0x0c, "TextImage.font");
_Static_assert(offsetof(DrawAcross4x_TextImage, x) == 0x58, "TextImage.x");

/* what Canvas_GetBounds hands back: the clip rectangle, right and bottom being the size */
typedef struct Bounds {
    int32_t left;           /* 0x00 */
    int32_t top;            /* 0x04 */
    int32_t width;          /* 0x08 */
    int32_t height;         /* 0x0c */
} Bounds;

/* Draws the text at four times its size, shrinks it back down onto the image and blends a copy over the result */
GAME_FN(0x561ad0, THISCALL, uint32_t, TextImage_DrawAcross4x, (DrawAcross4x_TextImage *image)) {
    uint32_t holderStore[3];
    CanvasRef *holder = (CanvasRef *)holderStore;
    Font *font = &image->font;

    int32_t textWidth, textHeight;
    int32_t bigWidth, bigHeight;

    CALL(Font_Measure, font, &textWidth, &textHeight);
    if (textWidth == 0 || textHeight == 0) {
        textWidth = 1;
        textHeight = 1;
    }

    uint32_t loaded = CALL(Canvas_IsLoaded, image->canvas);
    uint32_t vtbl = image->vtbl;

    if ((loaded & 0xff) == 0) {
        /* grow the canvas to fit the text */
        if (CALL_THIS(FIELD(uint32_t, (uint8_t *)vtbl, 0x68), image, textWidth, textHeight, 0) != 0) {
            return 1;
        }
    } else {
        /* read back the canvas size */
        CALL_THIS(FIELD(uint32_t, (uint8_t *)vtbl, 0x38), image, &textWidth, &textHeight);
    }

    uint32_t oldColor2 = image->font.color2;
    uint32_t oldColor1 = image->font.color1;

    CALL(Font_SetShadowColor, font, 0xffffffff);
    CALL(Font_SetColor, font, 0x00ffffff);

    uint32_t oldQuality = image->font.quality;
    CALL(Font_SetQuality, font, 4);

    uint32_t oldHeight = image->font.height;
    uint32_t oldLineHeight = image->font.line_height;

    CALL(Font_SetHeight, font, oldHeight * 4);
    CALL(Font_SetLineHeight, font, oldLineHeight * 4);

    CALL(CanvasRef_Construct, holder);
    Canvas *work = holder->canvas;
    CALL(Canvas_SetUseDib, work, 1);

    CALL(Font_Measure, font, &bigWidth, &bigHeight);
    if (bigWidth == 0 || bigHeight == 0) {
        bigWidth = 1;
        bigHeight = 1;
    }

    if (CALL(Canvas_CreateCleared, work, bigWidth, bigHeight) != 0) {
        CALL(CanvasRef_Destruct, holder);
        return 2;
    }

    uint32_t dc = CALL(Canvas_GetDC, work);
    CALL(Font_DrawText, font, dc, image->x * 4, image->y * 4);

    bigWidth >>= 2;
    bigHeight >>= 2;
    if (bigWidth < textWidth) {
        textWidth = bigWidth;
    }
    if (bigHeight < textHeight) {
        textHeight = bigHeight;
    }

    /* oldColor2 with its red and blue channels swapped */
    uint32_t tint = ((oldColor2 >> 16) & 0xff) + ((oldColor2 & 0xff) << 16) + (oldColor2 & 0xff00);

    if (textHeight > 0) {
        int32_t row;
        for (row = 0; row < textHeight; row++) {
            uint32_t dstCanvas = (uint32_t)image->canvas;
            Bounds *dstBounds = (Bounds *)CALL(Canvas_GetBounds, dstCanvas);
            uint32_t dstPixels = CALL(Canvas_GetPixels, dstCanvas);
            uint32_t dstStride = (uint32_t)dstBounds->width;
            uint32_t *dst = (uint32_t *)(dstPixels + (dstStride * (uint32_t)row) * 4u);

            Bounds *srcBounds = (Bounds *)CALL(Canvas_GetBounds, work);
            uint32_t srcPixels = CALL(Canvas_GetPixels, work);
            uint32_t srcStride = (uint32_t)srcBounds->width;
            /* each output pixel averages a 4x4 block; only the blue byte is kept */
            uint32_t *row0 = (uint32_t *)(srcPixels + ((srcStride * (uint32_t)row) << 4));
            Bounds *srcBounds1 = (Bounds *)CALL(Canvas_GetBounds, work);
            uint32_t *row1 = row0 + (uint32_t)srcBounds1->width;
            Bounds *srcBounds2 = (Bounds *)CALL(Canvas_GetBounds, work);
            uint32_t *row2 = row1 + (uint32_t)srcBounds2->width;
            Bounds *srcBounds3 = (Bounds *)CALL(Canvas_GetBounds, work);
            uint32_t *row3 = row2 + (uint32_t)srcBounds3->width;

            int32_t column;
            for (column = 0; column < textWidth; column++) {
                uint32_t sum =
                    (row3[3] & 0xff) + (row3[2] & 0xff) + (row3[1] & 0xff) + (row3[0] & 0xff) +
                    (row2[3] & 0xff) + (row2[2] & 0xff) + (row2[1] & 0xff) + (row2[0] & 0xff) +
                    (row1[3] & 0xff) + (row1[2] & 0xff) + (row1[1] & 0xff) + (row1[0] & 0xff) +
                    (row0[3] & 0xff) + (row0[2] & 0xff) + (row0[1] & 0xff) + (row0[0] & 0xff);

                *dst = ((sum & 0xff0) << 20) + tint;

                dst++;
                row0 += 4;
                row1 += 4;
                row2 += 4;
                row3 += 4;
            }
        }
    }

    CALL(Font_SetHeight, font, oldHeight);
    CALL(Font_SetLineHeight, font, oldLineHeight);

    if (oldColor1 != 0xffffffff) {
        uint32_t shadowStore[0x19];
        DrawAcross4x_TextImage *shadow = (DrawAcross4x_TextImage *)shadowStore;

        CALL(TextImage_Init, shadow);

        uint32_t noPosition = String_NoPosition;
        CALL(String_AssignSub, (uint32_t)&shadow->font.text, (uint32_t)&image->font.text, 0, noPosition);

        /* the Font at 0x0c: quality, colors, sizes, face, then the pen offsets */
        shadow->font.quality = image->font.quality;
        shadow->font.color1 = image->font.color1;
        shadow->font.color2 = image->font.color2;
        shadow->font.back_color = image->font.back_color;
        shadow->font.height = image->font.height;

        uint32_t noPosition2 = String_NoPosition;
        CALL(String_AssignSub, (uint32_t)&shadow->font.face, (uint32_t)&image->font.face, 0, noPosition2);

        shadow->font.line_height = image->font.line_height;
        shadow->font.weight = image->font.weight;
        shadow->font.underline = image->font.underline;
        shadow->font.italic = image->font.italic;
        shadow->font.offset_y = image->font.offset_y;
        shadow->font.strikeout = image->font.strikeout;
        shadow->font.offset_x = image->font.offset_x;

        CALL(Font_SetColor, &shadow->font, oldColor1);
        CALL(Font_SetShadowColor, &shadow->font, 0xffffffff);

        shadow->x = shadow->font.offset_x;
        shadow->y = shadow->font.offset_y;

        CALL(TextImage_Draw4x, shadow);

        if (textHeight > 0) {
            int32_t row;
            for (row = 0; row < textHeight; row++) {
                uint32_t dstCanvas = (uint32_t)image->canvas;
                Bounds *dstBounds = (Bounds *)CALL(Canvas_GetBounds, dstCanvas);
                uint32_t dstPixels = CALL(Canvas_GetPixels, dstCanvas);
                uint32_t dstStride = (uint32_t)dstBounds->width;
                uint32_t *dst = (uint32_t *)(dstPixels + (dstStride * (uint32_t)row) * 4u);

                uint32_t srcCanvas = (uint32_t)shadow->canvas;
                Bounds *srcBounds = (Bounds *)CALL(Canvas_GetBounds, srcCanvas);
                uint32_t srcPixels = CALL(Canvas_GetPixels, srcCanvas);
                uint32_t srcStride = (uint32_t)srcBounds->width;
                uint32_t *src = (uint32_t *)(srcPixels + (srcStride * (uint32_t)row) * 4u);

                int32_t column;
                for (column = 0; column < textWidth; column++) {
                    uint32_t shadePixel = *src;
                    uint32_t mainPixel = *dst;

                    uint32_t mainAlpha = mainPixel >> 24;
                    uint32_t shadeAlpha = shadePixel >> 24;
                    uint32_t blend = (shadeAlpha * (255 - mainAlpha)) / 255;
                    uint32_t alpha = mainAlpha + blend;

                    if (alpha != 0) {
                        if (blend == 0) {
                            *src = mainPixel;
                        } else {
                            uint32_t red =
                                (((mainPixel & 0xff0000) * mainAlpha) +
                                 ((shadePixel & 0xff0000) * blend)) / alpha;
                            uint32_t green =
                                (((mainPixel & 0xff00) * mainAlpha) +
                                 ((shadePixel & 0xff00) * blend)) / alpha;
                            uint32_t blue =
                                (((mainPixel & 0xff) * mainAlpha) +
                                 ((shadePixel & 0xff) * blend)) / alpha;
                            *dst = (red & 0xff0000) + (green & 0xff00) + blue + (alpha << 24);
                        }
                    }

                    dst++;
                    src++;
                }
            }
        }

        shadow->vtbl = ADDR(TextImage_Vtable);
        CALL(Font_Destruct, &shadow->font);
        CALL(CanvasRef_Destruct, shadow);
    }

    CALL(Font_SetQuality, font, oldQuality);
    CALL(Font_SetColor, font, oldColor2);
    CALL(Font_SetShadowColor, font, oldColor1);

    Canvas *canvas = image->canvas;
    uint32_t canvasVtbl = canvas->vtbl;
    uint8_t *flag = (uint8_t *)CALL_THIS(FIELD(uint32_t, (uint8_t *)canvasVtbl, 0x90), canvas);
    *flag = 1;

    CALL(CanvasRef_Destruct, holder);
    return 0;
}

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

/* blends image over top, the result goes into image */
static inline void DrawDown4x_BlendPixel(uint32_t *image, uint32_t *top)
{
    uint32_t over = *image;
    uint32_t under = *top;
    uint32_t over_alpha = over >> 24;
    uint32_t under_part = (under >> 24) * (0xff - over_alpha) / 0xff;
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

static inline uint32_t SumLowBytes(uint32_t pixels)
{
    const uint32_t *p = (const uint32_t *)pixels;
    return (p[0] & 0xff) + (p[1] & 0xff) + (p[2] & 0xff) + (p[3] & 0xff);
}

/* Renders the text at four times the size, shrinks it for smooth edges, and draws it rotated onto the canvas. */
GAME_FN(0x562810, THISCALL, uint32_t, TextImage_DrawDown4x, (TextImage *self))
{
    int32_t width, height, big_width, big_height;
    /* the loops also keep their counters and pointers in these two, before the size is asked for at the end */
    uint32_t canvas_height, canvas_width;
    CanvasRef big, small;
    TextImage copy;
    uint32_t old_quality, old_color2, old_color1, old_line_height, old_height, old_offset_x, old_offset_y;
    Canvas *big_canvas, *small_canvas;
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
    CALL(Font_SetHeight, &self->font, old_height * 4);
    CALL(Font_SetLineHeight, &self->font, old_line_height * 4);

    CALL(CanvasRef_Construct, &big);
    big_canvas = big.canvas;
    CALL(Canvas_SetUseDib, big_canvas, 1);
    CALL(Font_Measure, &self->font, &big_width, &big_height);
    if (big_width == 0 || big_height == 0) {
        big_height = 1;
        big_width = 1;
    }
    if (CALL(Canvas_CreateCleared, big_canvas, big_width, big_height) != 0) {
        CALL(CanvasRef_Destruct, &big);
        return 2;
    }

    dc = CALL(Canvas_GetDC, big_canvas);
    CALL(Font_DrawText, &self->font, dc, self->x * 4, self->y * 4);

    /* the offsets are swapped for the turned text */
    old_offset_x = self->font.offset_x;
    old_offset_y = self->font.offset_y;
    CALL(Font_SetOffset, &self->font, old_offset_y, 0 - old_offset_x);

    CALL(CanvasRef_Construct, &small);
    small_canvas = small.canvas;
    CALL(Canvas_SetUseDib, small_canvas, 1);
    if (CALL(Canvas_CreateCleared, small_canvas, width, height) != 0) {
        CALL(CanvasRef_Destruct, &small);
        CALL(CanvasRef_Destruct, &big);
        return 2;
    }

    big_width = ((uint32_t)big_width >> 2) | (big_width < 0 ? 0xc0000000 : 0);
    big_height = ((uint32_t)big_height >> 2) | (big_height < 0 ? 0xc0000000 : 0);
    if (big_width < width)
        width = big_width;
    if (big_height < height)
        height = big_height;

    canvas_width = ((old_color2 >> 16) & 0xff) + ((old_color2 & 0xff) << 16) + (old_color2 & 0xff00);
    canvas_height = 0;
    for (int32_t row = 0; row < height; row++) {
        uint32_t out = RowStart(small.canvas, row);
        Canvas *canvas = big.canvas;
        uint32_t row0 = RowStart(canvas, row * 4);
        uint32_t bounds = CALL(Canvas_GetBounds, canvas);
        uint32_t row1 = row0 + FIELD(uint32_t, bounds, 8) * 4;
        bounds = CALL(Canvas_GetBounds, canvas);
        uint32_t row2 = row1 + FIELD(uint32_t, bounds, 8) * 4;
        bounds = CALL(Canvas_GetBounds, canvas);
        uint32_t row3 = row2 + FIELD(uint32_t, bounds, 8) * 4;
        for (int32_t col = 0; col < width; col++) {
            uint32_t sum = SumLowBytes(row3) + SumLowBytes(row2) + SumLowBytes(row1) + SumLowBytes(row0);
            *(uint32_t *)out = ((sum & 0xff0) << 20) + canvas_width;
            out += 4;
            row0 += 16;
            row1 += 16;
            row2 += 16;
            row3 += 16;
        }
        canvas_height = row + 1;
    }

    CALL(Font_SetHeight, &self->font, old_height);
    CALL(Font_SetLineHeight, &self->font, old_line_height);

    if (old_color1 != 0xffffffff) {
        CALL(TextImage_Init, &copy);
        CALL(String_AssignSub, &copy.font.text, &self->font.text, 0, String_NoPosition);

        copy.font.quality = self->font.quality;
        copy.font.color1 = self->font.color1;
        copy.font.color2 = self->font.color2;
        copy.font.back_color = self->font.back_color;
        copy.font.height = self->font.height;

        CALL(String_AssignSub, &copy.font.face, &self->font.face, 0, String_NoPosition);

        copy.font.line_height = self->font.line_height;
        copy.font.weight = self->font.weight;
        copy.font.underline = self->font.underline;
        copy.font.italic = self->font.italic;
        copy.font.offset_y = self->font.offset_y;
        copy.font.strikeout = self->font.strikeout;
        copy.font.offset_x = self->font.offset_x;

        CALL(Font_SetColor, &copy.font, old_color1);
        CALL(Font_SetShadowColor, &copy.font, 0xffffffff);

        copy.x = copy.font.offset_x;
        copy.y = copy.font.offset_y;

        CALL(TextImage_Draw4x, &copy);

        canvas_width = 0;
        for (int32_t row = 0; row < height; row++) {
            canvas_height = RowStart(small.canvas, row);
            uint32_t over = RowStart(copy.image.canvas, row);
            for (int32_t col = 0; col < width; col++) {
                DrawDown4x_BlendPixel((uint32_t *)canvas_height, (uint32_t *)over);
                canvas_height += 4;
                over += 4;
            }
            canvas_width = row + 1;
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
    for (int32_t row = 0; row < height; row++) {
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

GAME_EMPTY_INIT(0x562fc0, TextImage_StaticInit)
