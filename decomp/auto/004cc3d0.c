#include "../types/surface.h"

/* the part of the original's frame the mosaic uses */
typedef struct MosaicFrame {
    uint8_t unused_00[0x3c];
    uint8_t pixel[3];
    uint8_t unused_3f[0x5c - 0x3f];
    int32_t clipped[4];
} MosaicFrame;

/* the volatile accesses keep this a pixel by pixel loop */
static void FillBlock16(uint32_t corner, int32_t width, int32_t height, int32_t pitch) {
    uint16_t value = *(volatile uint16_t *)corner;
    if (height > 0) {
        uint32_t row = corner;
        int32_t rows = height;
        do {
            if (width > 0) {
                uint32_t pixel = row;
                int32_t cols = width;
                do {
                    *(volatile uint16_t *)pixel = value;
                    pixel += 2;
                } while (--cols != 0);
            }
            row += pitch;
        } while (--rows != 0);
    }
}

/* turns a rectangle of the surface into blocks of step by step pixels */
GAME_FN(0x4cc3d0, THISCALL, uint32_t, Surface_Mosaic, (Surface *self, int32_t step, int32_t *rect)) {
    if (step == 0)
        return 1;
    if (CALL(Surface_Lock, self) != 0)
        return 1;

    MosaicFrame *frame = (MosaicFrame *)guest_frame();

    switch (self->format) {
    case PIXELS_565:
    case PIXELS_555: {
        int32_t *bounds = (int32_t *)CALL(Canvas_ClipRect, &self->ready, frame->clipped, rect);
        int32_t left = bounds[0], top = bounds[1], right = bounds[2], bottom = bounds[3];
        int32_t pitch = self->pitch;
        uint8_t *pixels = self->pixels;

        if (top < bottom) {
            uint32_t row_offset = top * pitch;
            int32_t height_left = bottom - top;
            for (int32_t y = top; y < bottom; y += step) {
                int32_t block_h = y + step > bottom ? height_left : step;
                uint32_t corner = (uint32_t)pixels + row_offset + left * 2;
                int32_t width_left = right - left;
                for (int32_t x = left; x < right; x += step) {
                    int32_t block_w = x + step > right ? width_left : step;
                    FillBlock16(corner, block_w, block_h, pitch);
                    width_left -= step;
                    corner += step * 2;
                }
                height_left -= step;
                row_offset += pitch * step;
            }
        }
        break;
    }

    case PIXELS_RGB24: {
        int32_t *bounds = (int32_t *)CALL(Canvas_ClipRect, &self->ready, frame->clipped, rect);
        int32_t left = bounds[0], top = bounds[1], right = bounds[2], bottom = bounds[3];
        int32_t pitch = self->pitch;
        uint8_t *pixels = self->pixels;

        if (top < bottom) {
            uint32_t row_offset = top * pitch;
            int32_t height_left = bottom - top;
            for (int32_t y = top; y < bottom; y += step) {
                int32_t block_h = y + step > bottom ? height_left : step;
                uint32_t corner = (uint32_t)pixels + row_offset + left * 3;
                int32_t width_left = right - left;
                for (int32_t x = left; x < right; x += step) {
                    int32_t block_w = x + step > right ? width_left : step;
                    CALL(Pixel24_Copy, frame->pixel, corner);
                    if (block_h > 0) {
                        uint32_t row = corner;
                        int32_t rows = block_h;
                        do {
                            if (block_w > 0) {
                                uint32_t pixel = row;
                                int32_t cols = block_w;
                                do {
                                    CALL(Pixel24_Copy, pixel, frame->pixel);
                                    pixel += 3;
                                } while (--cols != 0);
                            }
                            row += pitch;
                        } while (--rows != 0);
                    }
                    width_left -= step;
                    corner += step * 3;
                }
                height_left -= step;
                row_offset += pitch * step;
            }
        }
        break;
    }

    case PIXELS_BGR24:
        CALL(Surface_MosaicRect24, (uint32_t)rect & 0xffffff, &self->ready, step, rect);
        break;

    case PIXELS_RGB32:
    case PIXELS_BGR32:
    case PIXELS_RGBA32:
    case PIXELS_BGRA32:
        CALL(Surface_MosaicRect32, rect, &self->ready, step, rect);
        break;

    case PIXELS_ALPHA565:
    case PIXELS_ALPHA555:
        CALL(Surface_MosaicRect24In32, rect, &self->ready, step, rect);
        break;

    default:
        break;
    }

    CALL(Surface_Unlock, self);
    return 0;
}
