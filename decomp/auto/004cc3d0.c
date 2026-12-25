#include "../types/surface.h"

/* Clipped rectangle fill/blit dispatcher for the surface's current pixel mode. */
GAME_FN(0x4cc3d0, THISCALL, uint32_t, Surface_Mosaic, (Surface *self, int32_t step, int32_t *rect)) {
    if (step == 0) {
        return 1;
    }
    if (CALL(Surface_Lock, self) != 0) {
        return 1;
    }

    uint8_t *frame = (uint8_t *)guest_frame();

    switch (self->format) {
    case PIXELS_565:
    case PIXELS_555: {
        int32_t *out_rect = (int32_t *)(frame + 0x5c);
        int32_t *bounds = (int32_t *)(uintptr_t)CALL(Canvas_ClipRect, (uint8_t *)self + 0x0c,
                                                    out_rect, rect);
        int32_t left = bounds[0];
        int32_t top = bounds[1];
        int32_t right = bounds[2];
        int32_t bottom = bounds[3];
        int32_t pitch = self->pitch;
        uint8_t *pixels = self->pixels;

        if (top < bottom) {
            uint32_t row_off = (uint32_t)top * (uint32_t)pitch;
            uint32_t row_adv = (uint32_t)pitch * (uint32_t)step;
            int32_t neg_step = (int32_t)(0u - (uint32_t)step);
            int32_t rem_h = (int32_t)((uint32_t)bottom - (uint32_t)top);
            int32_t y = top;
            uint32_t step2 = (uint32_t)step * 2u;

            for (;;) {
                int32_t y_next = (int32_t)((uint32_t)y + (uint32_t)step);
                int32_t block_h = (y_next > bottom) ? rem_h : step;

                if (left < right) {
                    int32_t rem_w = (int32_t)((uint32_t)right - (uint32_t)left);
                    uint32_t ptr = (uintptr_t)pixels + row_off + (uint32_t)left * 2u;
                    int32_t x = left;

                    for (;;) {
                        int32_t x_next = (int32_t)((uint32_t)x + (uint32_t)step);
                        int32_t block_w = (x_next > right) ? rem_w : step;
                        uint16_t value = *(volatile uint16_t *)(uintptr_t)ptr;

                        if (block_h > 0) {
                            uint32_t row_ptr = ptr;
                            int32_t rows = block_h;
                            do {
                                uint32_t p = row_ptr;
                                if (block_w > 0) {
                                    int32_t cols = block_w;
                                    do {
                                        *(volatile uint16_t *)(uintptr_t)p = value;
                                        p += 2u;
                                    } while (--cols != 0);
                                }
                                row_ptr = (uint32_t)((uint32_t)row_ptr + (uint32_t)pitch);
                            } while (--rows != 0);
                        }

                        x = x_next;
                        rem_w = (int32_t)((uint32_t)rem_w + (uint32_t)neg_step);
                        ptr = (uint32_t)((uint32_t)ptr + step2);
                        if (!(x < right)) {
                            break;
                        }
                    }
                }

                y = y_next;
                rem_h = (int32_t)((uint32_t)rem_h + (uint32_t)neg_step);
                row_off = (uint32_t)((uint32_t)row_off + row_adv);
                if (!(y < bottom)) {
                    break;
                }
            }
        }
        break;
    }

    case PIXELS_RGB24: {
        int32_t *out_rect = (int32_t *)(frame + 0x5c);
        int32_t *bounds = (int32_t *)(uintptr_t)CALL(Canvas_ClipRect, (uint8_t *)self + 0x0c,
                                                    out_rect, rect);
        int32_t left = bounds[0];
        int32_t top = bounds[1];
        int32_t right = bounds[2];
        int32_t bottom = bounds[3];
        int32_t pitch = self->pitch;
        uint8_t *pixels = self->pixels;

        if (top < bottom) {
            uint32_t row_off = (uint32_t)top * (uint32_t)pitch;
            uint32_t row_adv = (uint32_t)pitch * (uint32_t)step;
            int32_t neg_step = (int32_t)(0u - (uint32_t)step);
            int32_t rem_h = (int32_t)((uint32_t)bottom - (uint32_t)top);
            int32_t y = top;
            uint32_t step3 = (uint32_t)step * 3u;
            uint8_t *triple = frame + 0x3c;

            for (;;) {
                int32_t y_next = (int32_t)((uint32_t)y + (uint32_t)step);
                int32_t block_h = (y_next > bottom) ? rem_h : step;

                if (left < right) {
                    int32_t rem_w = (int32_t)((uint32_t)right - (uint32_t)left);
                    uint32_t ptr = (uintptr_t)pixels + row_off + (uint32_t)left * 3u;
                    int32_t x = left;

                    for (;;) {
                        int32_t x_next = (int32_t)((uint32_t)x + (uint32_t)step);
                        int32_t block_w = (x_next > right) ? rem_w : step;

                        CALL(Pixel24_Copy, triple, (void *)(uintptr_t)ptr);

                        if (block_h > 0) {
                            uint32_t row_ptr = ptr;
                            int32_t rows = block_h;
                            do {
                                if (block_w > 0) {
                                    uint32_t dest = row_ptr;
                                    int32_t cols = block_w;
                                    do {
                                        CALL(Pixel24_Copy, (void *)(uintptr_t)dest, triple);
                                        dest += 3u;
                                    } while (--cols != 0);
                                }
                                row_ptr = (uint32_t)((uint32_t)row_ptr + (uint32_t)pitch);
                            } while (--rows != 0);
                        }

                        x = x_next;
                        rem_w = (int32_t)((uint32_t)rem_w + (uint32_t)neg_step);
                        ptr = (uint32_t)((uint32_t)ptr + step3);
                        if (!(x < right)) {
                            break;
                        }
                    }
                }

                y = y_next;
                rem_h = (int32_t)((uint32_t)rem_h + (uint32_t)neg_step);
                row_off = (uint32_t)((uint32_t)row_off + row_adv);
                if (!(y < bottom)) {
                    break;
                }
            }
        }
        break;
    }

    case PIXELS_BGR24: {
        uint32_t packed = (uint32_t)(uintptr_t)rect & 0x00ffffff;
        CALL(Surface_MosaicRect24, packed, (uint8_t *)self + 0x0c, step, rect);
        break;
    }

    case PIXELS_RGB32:
    case PIXELS_BGR32:
    case PIXELS_RGBA32:
    case PIXELS_BGRA32:
        CALL(Surface_MosaicRect32, rect, (uint8_t *)self + 0x0c, step, rect);
        break;

    case PIXELS_ALPHA565:
    case PIXELS_ALPHA555:
        CALL(Surface_MosaicRect24In32, rect, (uint8_t *)self + 0x0c, step, rect);
        break;

    default:
        break;
    }

    CALL(Surface_Unlock, self);
    return 0;
}
