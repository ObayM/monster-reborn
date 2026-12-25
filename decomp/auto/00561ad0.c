#include "../types/font.h"

/* Draws the text at four times its size, shrinks it back down onto the image and blends a copy over the result */
GAME_FN(0x561ad0, THISCALL, uint32_t, TextImage_DrawAcross4x, (uint8_t *self)) {
    uint32_t holderStore[3];
    uint8_t *holder = (uint8_t *)holderStore;
    Font *font = (Font *)(self + 0x0c);

    int32_t width, height;
    int32_t workW, workH;

    CALL(Font_Measure, font, &width, &height);
    if (width == 0 || height == 0) {
        width = 1;
        height = 1;
    }

    uint32_t loaded = CALL(Canvas_IsLoaded, FIELD(uint32_t, self, 0x08));
    uint32_t vtbl = FIELD(uint32_t, self, 0x00);

    if ((loaded & 0xffu) == 0) {
        if (CALL_THIS(FIELD(uint32_t, (uint8_t *)vtbl, 0x68), self, width, height, 0u) != 0) {
            return 1;
        }
    } else {
        CALL_THIS(FIELD(uint32_t, (uint8_t *)vtbl, 0x38), self, &width, &height);
    }

    uint32_t old_color2 = FIELD(uint32_t, self, 0x24);
    uint32_t old_color1 = FIELD(uint32_t, self, 0x28);

    CALL(Font_SetShadowColor, font, 0xffffffffu);
    CALL(Font_SetColor, font, 0x00ffffffu);

    uint32_t old_quality = FIELD(uint32_t, self, 0x20);
    CALL(Font_SetQuality, font, 4u);

    uint32_t old_height = FIELD(uint32_t, self, 0x30);
    uint32_t old_line_height = FIELD(uint32_t, self, 0x44);

    CALL(Font_SetHeight, font, old_height * 4u);
    CALL(Font_SetLineHeight, font, old_line_height * 4u);

    CALL(CanvasRef_Construct, holder);
    uint32_t surface = FIELD(uint32_t, holder, 0x08);
    CALL(Canvas_SetUseDib, surface, 1u);

    CALL(Font_Measure, font, &workW, &workH);
    if (workW == 0 || workH == 0) {
        workW = 1;
        workH = 1;
    }

    if (CALL(Canvas_CreateCleared, surface, workW, workH) != 0) {
        CALL(CanvasRef_Destruct, holder);
        return 2;
    }

    uint32_t dc = CALL(Canvas_GetDC, surface);
    CALL(Font_DrawText, font, dc, FIELD(uint32_t, self, 0x58) * 4u, FIELD(uint32_t, self, 0x5c) * 4u);

    workW >>= 2;
    workH >>= 2;
    if (workW < width) {
        width = workW;
    }
    if (workH < height) {
        height = workH;
    }

    uint32_t tint = ((old_color2 >> 16) & 0xffu) + ((old_color2 & 0xffu) << 16) + (old_color2 & 0xff00u);

    if (height > 0) {
        int32_t row;
        for (row = 0; row < height; row++) {
            uint32_t dstCanvas = FIELD(uint32_t, self, 0x08);
            uint32_t dstBounds = CALL(Canvas_GetBounds, dstCanvas);
            uint32_t dstPixels = CALL(Canvas_GetPixels, dstCanvas);
            uint32_t dstStride = FIELD(uint32_t, (uint8_t *)dstBounds, 0x08);
            uint32_t *dst = (uint32_t *)(dstPixels + (dstStride * (uint32_t)row) * 4u);

            uint32_t srcBounds = CALL(Canvas_GetBounds, surface);
            uint32_t srcPixels = CALL(Canvas_GetPixels, surface);
            uint32_t srcStride = FIELD(uint32_t, (uint8_t *)srcBounds, 0x08);
            uint32_t *row0 = (uint32_t *)(srcPixels + ((srcStride * (uint32_t)row) << 4));
            uint32_t srcBounds1 = CALL(Canvas_GetBounds, surface);
            uint32_t *row1 = row0 + FIELD(uint32_t, (uint8_t *)srcBounds1, 0x08);
            uint32_t srcBounds2 = CALL(Canvas_GetBounds, surface);
            uint32_t *row2 = row1 + FIELD(uint32_t, (uint8_t *)srcBounds2, 0x08);
            uint32_t srcBounds3 = CALL(Canvas_GetBounds, surface);
            uint32_t *row3 = row2 + FIELD(uint32_t, (uint8_t *)srcBounds3, 0x08);

            int32_t x;
            for (x = 0; x < width; x++) {
                uint32_t sum =
                    (row3[3] & 0xffu) + (row3[2] & 0xffu) + (row3[1] & 0xffu) + (row3[0] & 0xffu) +
                    (row2[3] & 0xffu) + (row2[2] & 0xffu) + (row2[1] & 0xffu) + (row2[0] & 0xffu) +
                    (row1[3] & 0xffu) + (row1[2] & 0xffu) + (row1[1] & 0xffu) + (row1[0] & 0xffu) +
                    (row0[3] & 0xffu) + (row0[2] & 0xffu) + (row0[1] & 0xffu) + (row0[0] & 0xffu);

                *dst = ((sum & 0xff0u) << 20) + tint;

                dst++;
                row0 += 4;
                row1 += 4;
                row2 += 4;
                row3 += 4;
            }
        }
    }

    CALL(Font_SetHeight, font, old_height);
    CALL(Font_SetLineHeight, font, old_line_height);

    if (old_color1 != 0xffffffffu) {
        uint32_t shadowStore[0x19];
        uint8_t *shadow = (uint8_t *)shadowStore;

        CALL(TextImage_Init, shadow);

        uint32_t noPos1 = String_NoPosition;
        CALL(String_AssignSub, shadow + 0x10, self + 0x10, 0u, noPos1);

        /* the Font at 0x0c: quality, colors, sizes, face, then the pen offsets */
        FIELD(uint32_t, shadow, 0x20) = FIELD(uint32_t, self, 0x20);
        FIELD(uint32_t, shadow, 0x28) = FIELD(uint32_t, self, 0x28);
        FIELD(uint32_t, shadow, 0x24) = FIELD(uint32_t, self, 0x24);
        FIELD(uint32_t, shadow, 0x2c) = FIELD(uint32_t, self, 0x2c);
        FIELD(uint32_t, shadow, 0x30) = FIELD(uint32_t, self, 0x30);

        uint32_t noPos2 = String_NoPosition;
        CALL(String_AssignSub, shadow + 0x34, self + 0x34, 0u, noPos2);

        FIELD(uint32_t, shadow, 0x44) = FIELD(uint32_t, self, 0x44);
        FIELD(uint32_t, shadow, 0x48) = FIELD(uint32_t, self, 0x48);
        FIELD(uint8_t, shadow, 0x4d) = FIELD(uint8_t, self, 0x4d);
        FIELD(uint8_t, shadow, 0x4c) = FIELD(uint8_t, self, 0x4c);
        FIELD(uint32_t, shadow, 0x54) = FIELD(uint32_t, self, 0x54);
        FIELD(uint8_t, shadow, 0x4e) = FIELD(uint8_t, self, 0x4e);
        FIELD(uint32_t, shadow, 0x50) = FIELD(uint32_t, self, 0x50);

        CALL(Font_SetColor, shadow + 0x0c, old_color1);
        CALL(Font_SetShadowColor, shadow + 0x0c, 0xffffffffu);

        FIELD(uint32_t, shadow, 0x58) = FIELD(uint32_t, shadow, 0x50);
        FIELD(uint32_t, shadow, 0x5c) = FIELD(uint32_t, shadow, 0x54);

        CALL(TextImage_Draw4x, shadow);

        if (height > 0) {
            int32_t row;
            for (row = 0; row < height; row++) {
                uint32_t dstCanvas = FIELD(uint32_t, self, 0x08);
                uint32_t dstBounds = CALL(Canvas_GetBounds, dstCanvas);
                uint32_t dstPixels = CALL(Canvas_GetPixels, dstCanvas);
                uint32_t dstStride = FIELD(uint32_t, (uint8_t *)dstBounds, 0x08);
                uint32_t *dst = (uint32_t *)(dstPixels + (dstStride * (uint32_t)row) * 4u);

                uint32_t srcCanvas = FIELD(uint32_t, shadow, 0x08);
                uint32_t srcBounds = CALL(Canvas_GetBounds, srcCanvas);
                uint32_t srcPixels = CALL(Canvas_GetPixels, srcCanvas);
                uint32_t srcStride = FIELD(uint32_t, (uint8_t *)srcBounds, 0x08);
                uint32_t *src = (uint32_t *)(srcPixels + (srcStride * (uint32_t)row) * 4u);

                int32_t x;
                for (x = 0; x < width; x++) {
                    uint32_t shadowPixel = *src;
                    uint32_t mainPixel = *dst;

                    uint32_t mainAlpha = mainPixel >> 24;
                    uint32_t shadowAlpha = shadowPixel >> 24;
                    uint32_t blend = (shadowAlpha * (255u - mainAlpha)) / 255u;
                    uint32_t alpha = mainAlpha + blend;

                    if (alpha != 0) {
                        if (blend == 0) {
                            *src = mainPixel;
                        } else {
                            uint32_t r =
                                (((mainPixel & 0xff0000u) * mainAlpha) +
                                 ((shadowPixel & 0xff0000u) * blend)) / alpha;
                            uint32_t g =
                                (((mainPixel & 0xff00u) * mainAlpha) +
                                 ((shadowPixel & 0xff00u) * blend)) / alpha;
                            uint32_t b =
                                (((mainPixel & 0xffu) * mainAlpha) +
                                 ((shadowPixel & 0xffu) * blend)) / alpha;
                            *dst = (r & 0xff0000u) + (g & 0xff00u) + b + (alpha << 24);
                        }
                    }

                    dst++;
                    src++;
                }
            }
        }

        FIELD(uint32_t, shadow, 0x00) = ADDR(TextImage_Vtable);
        CALL(Font_Destruct, shadow + 0x0c);
        CALL(CanvasRef_Destruct, shadow);
    }

    CALL(Font_SetQuality, font, old_quality);
    CALL(Font_SetColor, font, old_color2);
    CALL(Font_SetShadowColor, font, old_color1);

    uint32_t canvas = FIELD(uint32_t, self, 0x08);
    uint32_t canvasVtbl = FIELD(uint32_t, (uint8_t *)canvas, 0x00);
    uint8_t *flag = (uint8_t *)CALL_THIS(FIELD(uint32_t, (uint8_t *)canvasVtbl, 0x90), canvas);
    *flag = 1;

    CALL(CanvasRef_Destruct, holder);
    return 0;
}
