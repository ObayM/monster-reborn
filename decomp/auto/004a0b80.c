#include "../decomp.h"

/* Blits the source image into this canvas' pixel buffer, skipping every pixel whose low 24 bits
   match the key colour: a straight copy when self->unscaled is 1, otherwise a fixed point scaled
   copy driven by the x/y accumulator fields that Canvas_ClipBlit prepared. */
typedef struct SrcImage SrcImage;
typedef struct RenderObj RenderObj;
typedef struct RenderCtx RenderCtx;

struct SrcImage {
    uint8_t pad00[8];
    uint32_t pixels;     /* 0x08 pixel data base address */
    uint8_t pad0c[0x1c];
    int32_t stride;      /* 0x28 source row stride */
    uint8_t pad2c[0x24];
    uint32_t key_color;  /* 0x50 transparent/key color */
};
_Static_assert(offsetof(SrcImage, pixels) == 8 && offsetof(SrcImage, stride) == 0x28 &&
               offsetof(SrcImage, key_color) == 0x50, "SrcImage");

struct RenderObj {
    uint8_t pad00[8];
    SrcImage *canvas;    /* 0x08 */
};
_Static_assert(offsetof(RenderObj, canvas) == 8, "RenderObj");

struct RenderCtx {
    uint8_t pad00[8];
    uint32_t base;       /* 0x08 destination buffer base address */
    uint8_t pad0c[0x1c];
    int32_t pitch;       /* 0x28 destination row stride */
    uint8_t pad2c[0x3c];
    int32_t src_left;    /* 0x68 */
    int32_t src_top;     /* 0x6c */
    int32_t src_right;   /* 0x70 */
    uint8_t pad74[4];
    int32_t dst_left;    /* 0x78 */
    int32_t dst_top;     /* 0x7c */
    int32_t dst_right;   /* 0x80 */
    int32_t dst_bottom;  /* 0x84 */
    uint8_t pad88;
    uint8_t unscaled;    /* 0x89 */
    uint8_t pad8a[2];
    uint32_t x_error;    /* 0x8c */
    uint32_t x_add;      /* 0x90 */
    uint32_t x_wrap;     /* 0x94 */
    int32_t x_step;      /* 0x98 */
    uint32_t y_error;    /* 0x9c */
    uint32_t y_add;      /* 0xa0 */
    uint32_t y_wrap;     /* 0xa4 */
    int32_t y_step;      /* 0xa8 */
};
_Static_assert(offsetof(RenderCtx, base) == 0x08 && offsetof(RenderCtx, pitch) == 0x28 &&
               offsetof(RenderCtx, src_left) == 0x68 && offsetof(RenderCtx, src_top) == 0x6c &&
               offsetof(RenderCtx, src_right) == 0x70 && offsetof(RenderCtx, dst_left) == 0x78 &&
               offsetof(RenderCtx, dst_top) == 0x7c && offsetof(RenderCtx, dst_right) == 0x80 &&
               offsetof(RenderCtx, dst_bottom) == 0x84 && offsetof(RenderCtx, unscaled) == 0x89 &&
               offsetof(RenderCtx, x_error) == 0x8c && offsetof(RenderCtx, x_add) == 0x90 &&
               offsetof(RenderCtx, x_wrap) == 0x94 && offsetof(RenderCtx, x_step) == 0x98 &&
               offsetof(RenderCtx, y_error) == 0x9c && offsetof(RenderCtx, y_add) == 0xa0 &&
               offsetof(RenderCtx, y_wrap) == 0xa4 && offsetof(RenderCtx, y_step) == 0xa8, "RenderCtx");

GAME_FN(0x4a0b80, THISCALL, uint32_t, Canvas_DrawRgbKeyed,
        (RenderCtx *self, RenderObj *source_ref, uint32_t dst_x, uint32_t dst_y, uint32_t src_rect,
         uint32_t dst_size, uint32_t clip_rect))
{
    SrcImage *source;
    uint32_t width, height;
    int32_t src_pitch;
    uint32_t src_row_step, dst_row_step;
    uint32_t src_base, dst_base;

    source = source_ref->canvas;
    if (CALL(Canvas_ClipBlit, self, source_ref, dst_x, dst_y, src_rect, dst_size, clip_rect) != 0)
        return 0;

    width = (uint32_t)self->dst_right - (uint32_t)self->dst_left;
    height = (uint32_t)self->dst_bottom - (uint32_t)self->dst_top;
    src_pitch = source->stride;

    src_row_step = (uint32_t)src_pitch + (uint32_t)self->src_left * 4 - (uint32_t)self->src_right * 4;
    dst_row_step = (uint32_t)self->pitch - width * 4;
    src_base = source->pixels + (uint32_t)self->src_top * (uint32_t)src_pitch + (uint32_t)self->src_left * 4;
    dst_base = self->base + (uint32_t)self->pitch * (uint32_t)self->dst_top + (uint32_t)self->dst_left * 4;

    if (self->unscaled == 1) {
        uint32_t key_color = source->key_color;
        uint32_t src = src_base;
        uint32_t dst = dst_base;
        uint32_t rows = height;
        do {
            uint32_t cols = width;
            do {
                uint32_t pixel = *(uint32_t *)src;
                src += 4;
                pixel &= 0xffffff;
                if (pixel != key_color)
                    *(uint32_t *)dst = pixel;
                dst += 4;
                cols--;
            } while (cols != 0);
            dst += dst_row_step;
            src += src_row_step;
            rows--;
        } while (rows != 0);
        return 0;
    }

    {
        uint32_t key_color = source->key_color;
        uint32_t x_acc_base = self->x_error;
        uint32_t x_add = self->x_add;
        uint32_t x_wrap = self->x_wrap;
        uint32_t y_add = self->y_add;
        uint32_t y_wrap = self->y_wrap;
        uint32_t x_step_bytes = (uint32_t)self->x_step * 4;
        uint32_t y_row_add = (uint32_t)self->y_step * (uint32_t)src_pitch;
        uint32_t y_acc = self->y_error;
        uint32_t src = src_base;
        uint32_t dst = dst_base;
        uint32_t rows = height;
        do {
            uint32_t row_start = src;
            uint32_t x_acc = x_acc_base;
            uint32_t cols = width;
            do {
                uint32_t pixel = *(uint32_t *)src;
                src += x_step_bytes;
                pixel &= 0xffffff;
                if (pixel != key_color)
                    *(uint32_t *)dst = pixel;
                dst += 4;
                {
                    uint32_t next_x = x_acc + x_add;
                    uint32_t wrapped = (next_x < x_acc);
                    x_acc = next_x;
                    if (wrapped) {
                        src += 4;
                        x_acc -= x_wrap;
                    }
                }
                cols--;
            } while (cols != 0);
            dst += dst_row_step;
            src = row_start + y_row_add;
            {
                uint32_t next_y = y_acc + y_add;
                uint32_t wrapped = (next_y < y_acc);
                y_acc = next_y;
                if (wrapped) {
                    src += (uint32_t)src_pitch;
                    y_acc -= y_wrap;
                }
            }
            rows--;
        } while (rows != 0);
    }
    return 0;
}
