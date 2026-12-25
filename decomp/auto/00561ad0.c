#include "../types/canvas.h"
#include "../types/font.h"

/* A text image: the canvas it renders onto, the font it draws with, and where the text goes */
typedef struct TextImage {
    uint32_t vtbl;          /* 0x00 */
    uint32_t unknown_04;    /* 0x04 */
    Canvas *canvas;         /* 0x08 */
    Font font;              /* 0x0c */
    int32_t x;              /* 0x58 */
    int32_t y;              /* 0x5c */
} TextImage;
_Static_assert(offsetof(TextImage, canvas) == 0x08, "TextImage.canvas");
_Static_assert(offsetof(TextImage, font) == 0x0c, "TextImage.font");
_Static_assert(offsetof(TextImage, x) == 0x58, "TextImage.x");

/* what Canvas_GetBounds hands back: the clip rectangle, right and bottom being the size */
typedef struct Bounds {
    int32_t left;           /* 0x00 */
    int32_t top;            /* 0x04 */
    int32_t width;          /* 0x08 */
    int32_t height;         /* 0x0c */
} Bounds;

/* Draws the text at four times its size, shrinks it back down onto the image and blends a copy over the result */
GAME_FN(0x561ad0, THISCALL, uint32_t, TextImage_DrawAcross4x, (TextImage *image)) {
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
        TextImage *shadow = (TextImage *)shadowStore;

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
