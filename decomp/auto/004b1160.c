#include "../types/surface.h"

/* fills a rectangle (or runs a per-format draw helper) on a surface, chosen by the pixel format */
GAME_FN(0x4b1160, THISCALL, uint32_t, Surface_FillRect, (uint8_t *self, uint32_t param)) {
    uint32_t rect_buf[4];
    int32_t *rect;
    uint32_t fill;

    if (CALL(Surface_Lock, self) != 0) {
        return 1;
    }

    switch (((Surface *)self)->format) {
    case PIXELS_565:
    case PIXELS_555: {
        uint16_t color16 = FIELD(uint16_t, self, 0x70);
        uint32_t color32 = ((uint32_t)color16 << 16) | color16;
        int32_t left, top, right, bottom, width, chunks, rest, words, rows, pitch;
        int32_t left_odd, tail_odd;
        uint8_t *base, *row, *p;
        rect = (int32_t *)CALL(Canvas_ClipRect, self + 0xc, rect_buf, param);
        pitch = ((Surface *)self)->pitch;
        base = ((Surface *)self)->pixels;
        left = rect[0]; top = rect[1]; right = rect[2]; bottom = rect[3];
        width = right - left;
        left_odd = left & 1;
        if (left_odd) width--;
        chunks = width >> 3;
        rest = width & 7;
        tail_odd = rest & 1;
        words = rest >> 1;
        if (top < bottom) {
            rows = bottom - top;
            row = base + top * pitch + left * 2;
            do {
                p = row;
                if (left_odd) {
                    FIELD(uint16_t, p, 0) = color16;
                    p += 2;
                }
                if (chunks > 0) {
                    int32_t k = chunks;
                    do {
                        FIELD(uint32_t, p, 0) = color32;
                        FIELD(uint32_t, p, 4) = color32;
                        FIELD(uint32_t, p, 8) = color32;
                        FIELD(uint32_t, p, 12) = color32;
                        p += 16;
                        k--;
                    } while (k != 0);
                }
                if (words > 0) {
                    int32_t k;
                    for (k = 0; k < words; k++) {
                        FIELD(uint32_t, p, k * 4) = color32;
                    }
                    p += words * 4;
                }
                if (tail_odd) {
                    FIELD(uint16_t, p, 0) = color16;
                }
                row += pitch;
                rows--;
            } while (rows != 0);
        }
        break;
    }
    case PIXELS_RGB24: {
        uint8_t src[4] = {0, 0, 0, 0};
        uint8_t col[4] = {0, 0, 0, 0};
        int32_t left, top, right, bottom, chunks, rest, rows, pitch;
        uint8_t *base, *row, *p;
        fill = ((Surface *)self)->fill_pixel;
        src[0] = (uint8_t)fill;
        src[1] = (uint8_t)(fill >> 8);
        src[2] = (uint8_t)(fill >> 16);
        CALL(Pixel24_Copy, col, src);
        rect = (int32_t *)CALL(Canvas_ClipRect, self + 0xc, rect_buf, param);
        pitch = ((Surface *)self)->pitch;
        base = ((Surface *)self)->pixels;
        left = rect[0]; top = rect[1]; right = rect[2]; bottom = rect[3];
        chunks = (right - left) >> 3;
        rest = (right - left) & 7;
        if (top < bottom) {
            rows = bottom - top;
            row = base + top * pitch + left * 3;
            do {
                p = row;
                if (chunks > 0) {
                    int32_t k = chunks;
                    do {
                        CALL(Pixel24_Copy, p, col);
                        CALL(Pixel24_Copy, p + 3, col);
                        CALL(Pixel24_Copy, p + 6, col);
                        CALL(Pixel24_Copy, p + 9, col);
                        CALL(Pixel24_Copy, p + 12, col);
                        CALL(Pixel24_Copy, p + 15, col);
                        CALL(Pixel24_Copy, p + 18, col);
                        CALL(Pixel24_Copy, p + 21, col);
                        p += 24;
                        k--;
                    } while (k != 0);
                }
                if (rest > 0) {
                    int32_t k = rest;
                    do {
                        CALL(Pixel24_Copy, p, col);
                        p += 3;
                        k--;
                    } while (k != 0);
                }
                row += pitch;
                rows--;
            } while (rows != 0);
        }
        break;
    }
    case PIXELS_BGR24: {
        uint8_t src[4] = {0, 0, 0, 0};
        uint8_t col[4] = {0, 0, 0, 0};
        uint32_t packed, color24;
        fill = ((Surface *)self)->fill_pixel;
        src[0] = (uint8_t)fill;
        src[1] = (uint8_t)(fill >> 8);
        src[2] = (uint8_t)(fill >> 16);
        CALL(Pixel24_CopyBytewise, col, src);
        packed = (param & 0xffffffu) | (((uint32_t)(uintptr_t)(self + 0xc)) & 0xff000000u);
        color24 = (uint32_t)col[0] | ((uint32_t)col[1] << 8) | ((uint32_t)col[2] << 16);
        CALL(Surface_FillRect24, packed, self + 0xc, color24, param);
        break;
    }
    case PIXELS_RGB32:
    case PIXELS_BGR32:
        CALL(Surface_FillRect32, param, self + 0xc, ((Surface *)self)->fill_pixel, param);
        break;
    case PIXELS_ALPHA565:
    case PIXELS_ALPHA555: {
        uint8_t src[4] = {0, 0, 0, 0};
        uint32_t color;   /* Pixel16A_Copy copies three bytes, the fourth stays unset */
        fill = FIELD(uint16_t, self, 0x70);
        src[0] = (uint8_t)fill;
        src[1] = (uint8_t)(fill >> 8);
        CALL(Pixel16A_Copy, &color, src);
        CALL(Surface_FillRect24In32, param, self + 0xc, color, param);
        break;
    }
    case PIXELS_RGBA32:
    case PIXELS_BGRA32:
        fill = ((Surface *)self)->fill_pixel & 0xffffffu;
        CALL(Surface_FillRect32, param, self + 0xc, fill, param);
        break;
    default:
        break;
    }

    CALL(Surface_Unlock, self);
    return 0;
}
