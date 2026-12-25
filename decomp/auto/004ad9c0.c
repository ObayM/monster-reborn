#include "../types/surface.h"

/* Surface-to-surface blit with pixel-format conversion; dispatches on the two surfaces' pixel formats */

/* what Blit_ClipSetup fills into its output array */
enum {
    CLIP_FLAG = 0,        /* 1 for a straight copy, 0 for a stretch */
    CLIP_SRC_LEFT = 1,
    CLIP_SRC_TOP = 2,
    CLIP_SRC_RIGHT = 3,
    CLIP_DST_LEFT = 5,
    CLIP_DST_TOP = 6,
    CLIP_DST_RIGHT = 7,
    CLIP_DST_BOTTOM = 8,
    CLIP_X_ACC = 13,      /* stretch accumulators and steps, fixed point */
    CLIP_X_INC = 14,
    CLIP_X_DEC = 15,
    CLIP_X_SRC_STEP = 16,
    CLIP_Y_ACC = 17,
    CLIP_Y_INC = 18,
    CLIP_Y_DEC = 19,
    CLIP_ROW_STEP = 20,   /* source rows to skip per destination row */
};

/* how a pair of pixel formats gets blitted */
enum {
    BLIT_NONE = 0,        /* pair not handled */
    BLIT_COPY16 = 1,      /* both sides 16 bit, copy as is */
    BLIT_PER_PIXEL = 2,   /* convert pixel by pixel */
    BLIT_SPECIAL = 3,     /* one of the dedicated blit routines */
    BLIT_IGNORE = 5,      /* pair not handled, but only unlock and finish */
};

/* the flag byte of the blitter info the helpers work on */
#define BLIT_FLAG(o) (*(uint8_t *)(o))

/* dst and src point at the blitter info inside each Surface (surface + 0x0c): pitch at +8, pixels at +4 */
static void Blit_Copy16(uint8_t *dst, uint8_t *src, int32_t *o) {
    int32_t dst_pitch = FIELD(int32_t, dst, 8);
    int32_t src_pitch = FIELD(int32_t, src, 8);
    int32_t height = o[CLIP_DST_BOTTOM] - o[CLIP_DST_TOP];
    int32_t width = o[CLIP_DST_RIGHT] - o[CLIP_DST_LEFT];
    int32_t src_row_tail = src_pitch + (o[CLIP_SRC_LEFT] - o[CLIP_SRC_RIGHT]) * 2;
    int32_t dst_row_tail = dst_pitch - width * 2;
    uint8_t *sp = FIELD(uint8_t *, src, 4) + src_pitch * o[CLIP_SRC_TOP] + o[CLIP_SRC_LEFT] * 2;
    uint8_t *dp = FIELD(uint8_t *, dst, 4) + dst_pitch * o[CLIP_DST_TOP] + o[CLIP_DST_LEFT] * 2;

    if (BLIT_FLAG(o) != 0) {
        uint8_t odd = (uint8_t)o[CLIP_DST_LEFT] & 1;
        int32_t aligned = width;
        if (odd)
            aligned = width - 1;
        int32_t rem = aligned & 7;
        uint8_t tail = (uint8_t)rem & 1;
        int32_t words = rem >> 1;
        int32_t blocks = aligned >> 3;
        if (height > 0) {
            int32_t rows = height;
            do {
                if (odd) {
                    FIELD(uint16_t, dp, 0) = FIELD(uint16_t, sp, 0);
                    dp += 2;
                    sp += 2;
                }
                if (blocks > 0) {
                    int32_t k = blocks;
                    do {
                        FIELD(uint32_t, dp, 0) = FIELD(uint32_t, sp, 0);
                        FIELD(uint32_t, dp, 4) = FIELD(uint32_t, sp, 4);
                        FIELD(uint32_t, dp, 8) = FIELD(uint32_t, sp, 8);
                        FIELD(uint32_t, dp, 12) = FIELD(uint32_t, sp, 12);
                        sp += 16;
                        dp += 16;
                    } while (--k);
                }
                if (words > 0) {
                    int32_t k = words;
                    do {
                        FIELD(uint32_t, dp, 0) = FIELD(uint32_t, sp, 0);
                        sp += 4;
                        dp += 4;
                    } while (--k);
                }
                if (tail) {
                    FIELD(uint16_t, dp, 0) = FIELD(uint16_t, sp, 0);
                    dp += 2;
                    sp += 2;
                }
                sp += src_row_tail;
                dp += dst_row_tail;
            } while (--rows);
        }
    } else {
        if (height > 0) {
            uint32_t y_acc = (uint32_t)o[CLIP_Y_ACC];
            int32_t rows = height;
            do {
                y_acc += (uint32_t)o[CLIP_Y_INC];
                if ((int32_t)y_acc >= 0) {
                    sp += src_pitch;
                    y_acc -= (uint32_t)o[CLIP_Y_DEC];
                }
                uint8_t *row_sp = sp;
                if (width > 0) {
                    uint8_t *row_dp = dp;
                    uint32_t x_acc = (uint32_t)o[CLIP_X_ACC];
                    int32_t cols = width;
                    do {
                        x_acc += (uint32_t)o[CLIP_X_INC];
                        if ((int32_t)x_acc >= 0) {
                            sp += 2;
                            x_acc -= (uint32_t)o[CLIP_X_DEC];
                        }
                        FIELD(uint16_t, row_dp, 0) = FIELD(uint16_t, sp, 0);
                        sp += o[CLIP_X_SRC_STEP] * 2;
                        row_dp += 2;
                    } while (--cols);
                }
                sp = row_sp + src_pitch * o[CLIP_ROW_STEP];
                dp += dst_pitch;
            } while (--rows);
        }
    }
}

/* blit through a per-pixel conversion routine; dst_size is the destination pixel size in bytes.
 * dst and src point at the blitter info inside each Surface (surface + 0x0c) */
static void Blit_PerPixel(uint32_t fn, int32_t dst_size, uint8_t *dst, uint8_t *src, int32_t *o) {
    int32_t src_pitch = FIELD(int32_t, src, 8);
    int32_t dst_pitch = FIELD(int32_t, dst, 8);
    int32_t width = o[CLIP_DST_RIGHT] - o[CLIP_DST_LEFT];
    int32_t height = o[CLIP_DST_BOTTOM] - o[CLIP_DST_TOP];
    uint8_t *sp = FIELD(uint8_t *, src, 4) + src_pitch * o[CLIP_SRC_TOP] + o[CLIP_SRC_LEFT] * 2;
    uint8_t *dp = FIELD(uint8_t *, dst, 4) + dst_pitch * o[CLIP_DST_TOP] + o[CLIP_DST_LEFT] * dst_size;
    int32_t i;

    if (BLIT_FLAG(o) != 0) {
        int32_t rem = width & 7;
        int32_t blocks = width >> 3;
        int32_t src_row_tail = src_pitch + (rem + o[CLIP_SRC_LEFT] - o[CLIP_SRC_RIGHT]) * 2;
        int32_t dst_row_tail = dst_pitch + (rem - width) * dst_size;
        if (height > 0) {
            int32_t rows = height;
            do {
                if (blocks > 0) {
                    int32_t k = blocks;
                    do {
                        for (i = 0; i < 8; i++)
                            CALL_THIS(fn, (uint32_t)(uintptr_t)(dp + i * dst_size), (uint32_t)(uintptr_t)(sp + i * 2));
                        dp += 8 * dst_size;
                        sp += 16;
                    } while (--k);
                }
                if (rem > 0) {
                    for (i = 0; i < rem; i++)
                        CALL_THIS(fn, (uint32_t)(uintptr_t)(dp + i * dst_size), (uint32_t)(uintptr_t)(sp + i * 2));
                }
                dp += dst_row_tail;
                sp += src_row_tail;
            } while (--rows);
        }
    } else {
        if (height > 0) {
            uint32_t y_acc = (uint32_t)o[CLIP_Y_ACC];
            int32_t rows = height;
            do {
                y_acc += (uint32_t)o[CLIP_Y_INC];
                if ((int32_t)y_acc >= 0) {
                    sp += src_pitch;
                    y_acc -= (uint32_t)o[CLIP_Y_DEC];
                }
                uint8_t *row_sp = sp;
                uint8_t *s2 = sp;
                uint8_t *d2 = dp;
                uint32_t x_acc = (uint32_t)o[CLIP_X_ACC];
                if (width > 0) {
                    int32_t cols = width;
                    do {
                        x_acc += (uint32_t)o[CLIP_X_INC];
                        if ((int32_t)x_acc >= 0) {
                            s2 += 2;
                            x_acc -= (uint32_t)o[CLIP_X_DEC];
                        }
                        CALL_THIS(fn, (uint32_t)(uintptr_t)d2, (uint32_t)(uintptr_t)s2);
                        s2 += o[CLIP_X_SRC_STEP] * 2;
                        d2 += dst_size;
                    } while (--cols);
                }
                sp = row_sp + src_pitch * o[CLIP_ROW_STEP];
                dp += dst_pitch;
            } while (--rows);
        }
    }
}

GAME_FN(0x4ad9c0, THISCALL, uint32_t, Surface_BlitConvert, (Surface *self, Surface *src, int32_t x, int32_t y, uint32_t srcRect, uint32_t sizePtr, uint32_t clipRect)) {
    uint32_t kind = 0, fn = 0, fn_arg1 = 0, fn_arg3 = 0;
    int32_t dst_size = 0;
    int32_t o[21];
    uint32_t src_format, dst_format;

    if (CALL(Surface_Lock, self) != 0)
        return 1;
    if (src == 0) {
        CALL(Surface_Unlock, self);
        return 1;
    }
    if (CALL(Surface_Lock, src) != 0) {
        CALL(Surface_Unlock, self);
        return 1;
    }

    src_format = src->format;
    dst_format = self->format;

#define PIXEL_FN(f, d) do { kind = 2; fn = (f); dst_size = (d); } while (0)
/* where fn_arg1/fn_arg3 is 0 the original passes an empty by-value tag full of stack junk */
#define SPECIAL_FN(f, t1, t3) do { kind = 3; fn = (f); \
    fn_arg1 = (t1) ? (uint32_t)(uintptr_t)self : 0; \
    fn_arg3 = (t3) ? (uint32_t)(uintptr_t)self : 0; } while (0)

    switch (src_format) {
    case PIXELS_565:
        switch (dst_format) {
        case PIXELS_565: kind = 1; break;
        case PIXELS_555: PIXEL_FN(AT_Pixel555_From565, 2); break;
        case PIXELS_RGB24: PIXEL_FN(AT_Pixel24_Bgr565, 3); break;
        case PIXELS_BGR24: PIXEL_FN(AT_Pixel24_From565, 3); break;
        case PIXELS_RGB32: PIXEL_FN(AT_Pixel32_Bgr565, 4); break;
        case PIXELS_BGR32: PIXEL_FN(AT_Pixel32_From565, 4); break;
        case PIXELS_ALPHA565: PIXEL_FN(AT_Pixel16A_SetOpaque, 4); break;
        }
        break;
    case PIXELS_555:
        switch (dst_format) {
        case PIXELS_PALETTE: PIXEL_FN(AT_Pixel8_From555, 1); break;
        case PIXELS_565: PIXEL_FN(AT_Pixel565_From555, 2); break;
        case PIXELS_555: kind = 1; break;
        case PIXELS_RGB24: PIXEL_FN(AT_Pixel24_Bgr555, 3); break;
        case PIXELS_BGR24: SPECIAL_FN(AT_Blit_0x4b4170, 1, 0); break;
        case PIXELS_RGB32: SPECIAL_FN(AT_Blit_0x4b4580, 1, 1); break;
        case PIXELS_BGR32: SPECIAL_FN(AT_Blit_0x4b49b0, 1, 1); break;
        case PIXELS_ALPHA555: SPECIAL_FN(AT_Blit_0x4b4de0, 1, 1); break;
        }
        break;
    case PIXELS_RGB24:
        switch (dst_format) {
        case PIXELS_565: SPECIAL_FN(AT_Blit_0x4b50c0, 0, 1); break;
        case PIXELS_555: SPECIAL_FN(AT_Blit_0x4b5500, 0, 1); break;
        case PIXELS_RGB24: SPECIAL_FN(AT_Blit_0x4b5930, 0, 0); break;
        case PIXELS_BGR24: SPECIAL_FN(AT_Blit_0x4b5c70, 0, 0); break;
        case PIXELS_RGB32: SPECIAL_FN(AT_Blit_0x4b5fe0, 0, 1); break;
        case PIXELS_BGR32: SPECIAL_FN(AT_Blit_0x4b63c0, 0, 1); break;
        case PIXELS_RGBA32: SPECIAL_FN(AT_Blit_0x4b6790, 0, 1); break;
        }
        break;
    case PIXELS_BGR24:
        switch (dst_format) {
        case PIXELS_565: SPECIAL_FN(AT_Blit_0x4b6b70, 0, 1); break;
        case PIXELS_555: SPECIAL_FN(AT_Blit_0x4b6fb0, 0, 1); break;
        case PIXELS_RGB24: SPECIAL_FN(AT_Blit_0x4b73e0, 0, 0); break;
        case PIXELS_BGR24: SPECIAL_FN(AT_Blit_0x4b7750, 0, 0); break;
        case PIXELS_RGB32: SPECIAL_FN(AT_Blit_0x4b7a90, 0, 1); break;
        case PIXELS_BGR32: SPECIAL_FN(AT_Blit_0x4b7e70, 0, 1); break;
        case PIXELS_RGBA32: SPECIAL_FN(AT_Blit_0x4b8240, 0, 1); break;
        case PIXELS_BGRA32: SPECIAL_FN(AT_Blit_0x4b8620, 0, 1); break;
        }
        break;
    case PIXELS_RGB32:
        switch (dst_format) {
        case PIXELS_565: SPECIAL_FN(AT_Blit_0x4bfd00, 1, 1); break;
        case PIXELS_555: SPECIAL_FN(AT_Blit_0x4c0130, 1, 1); break;
        case PIXELS_RGB24: SPECIAL_FN(AT_Blit_0x4b89f0, 1, 0); break;
        case PIXELS_BGR24: SPECIAL_FN(AT_Blit_0x4b8d40, 1, 0); break;
        case PIXELS_RGB32: SPECIAL_FN(AT_Blit_0x4ba020, 1, 1); break;
        case PIXELS_BGR32: SPECIAL_FN(AT_Blit_0x4c0940, 1, 1); break;
        case PIXELS_RGBA32: SPECIAL_FN(AT_Blit_0x4b9090, 1, 1); break;
        }
        break;
    case PIXELS_BGR32:
        switch (dst_format) {
        case PIXELS_565: SPECIAL_FN(AT_Blit_0x4b9470, 1, 1); break;
        case PIXELS_555: SPECIAL_FN(AT_Blit_0x4b98a0, 1, 1); break;
        case PIXELS_RGB24: SPECIAL_FN(AT_Blit_0x4b9cd0, 1, 0); break;
        case PIXELS_BGR24: SPECIAL_FN(AT_Blit_0x4c11b0, 1, 0); break;
        case PIXELS_RGB32: SPECIAL_FN(AT_Blit_0x4c1500, 1, 1); break;
        case PIXELS_BGR32: SPECIAL_FN(AT_Blit_0x4ba020, 1, 1); break;
        case PIXELS_RGBA32: SPECIAL_FN(AT_Blit_0x4ba2c0, 1, 1); break;
        case PIXELS_BGRA32: SPECIAL_FN(AT_Blit_0x4ba6a0, 1, 1); break;
        }
        break;
    case PIXELS_ALPHA565:
        switch (dst_format) {
        case PIXELS_565: SPECIAL_FN(AT_Blit_0x4baa70, 1, 1); break;
        case PIXELS_555: SPECIAL_FN(AT_Blit_0x4baed0, 1, 1); break;
        case PIXELS_RGB24: SPECIAL_FN(AT_Blit_0x4bb330, 1, 0); break;
        case PIXELS_BGR24: SPECIAL_FN(AT_Blit_0x4bb740, 1, 0); break;
        case PIXELS_RGB32: SPECIAL_FN(AT_Blit_0x4bbb50, 1, 1); break;
        case PIXELS_BGR32: SPECIAL_FN(AT_Blit_0x4bbf70, 1, 1); break;
        case PIXELS_ALPHA565: SPECIAL_FN(AT_Blit_0x4bf0d0, 1, 1); break;
        case PIXELS_ALPHA555: SPECIAL_FN(AT_Blit_0x4bc390, 1, 1); break;
        case PIXELS_RGBA32: SPECIAL_FN(AT_Blit_0x4bc870, 1, 1); break;
        case PIXELS_BGRA32: SPECIAL_FN(AT_Blit_0x4bcd00, 1, 1); break;
        }
        break;
    case PIXELS_ALPHA555:
        switch (dst_format) {
        case PIXELS_565: SPECIAL_FN(AT_Blit_0x4bd1a0, 1, 1); break;
        case PIXELS_555: SPECIAL_FN(AT_Blit_0x4bd600, 1, 1); break;
        case PIXELS_RGB24: SPECIAL_FN(AT_Blit_0x4bda60, 1, 0); break;
        case PIXELS_BGR24: SPECIAL_FN(AT_Blit_0x4bde70, 1, 0); break;
        case PIXELS_RGB32: SPECIAL_FN(AT_Blit_0x4be280, 1, 1); break;
        case PIXELS_BGR32: SPECIAL_FN(AT_Blit_0x4be6b0, 1, 1); break;
        case PIXELS_ALPHA565: SPECIAL_FN(AT_Blit_0x4beae0, 1, 1); break;
        case PIXELS_ALPHA555: SPECIAL_FN(AT_Blit_0x4bf0d0, 1, 1); break;
        case PIXELS_RGBA32: SPECIAL_FN(AT_Blit_0x4bf3d0, 1, 1); break;
        case PIXELS_BGRA32: SPECIAL_FN(AT_Blit_0x4bf860, 1, 1); break;
        }
        break;
    case PIXELS_RGBA32:
        switch (dst_format) {
        case PIXELS_565: SPECIAL_FN(AT_Blit_0x4bfd00, 1, 1); break;
        case PIXELS_555: SPECIAL_FN(AT_Blit_0x4c0130, 1, 1); break;
        case PIXELS_RGB24: SPECIAL_FN(AT_Blit_0x4b89f0, 1, 0); break;
        case PIXELS_BGR24: SPECIAL_FN(AT_Blit_0x4b8d40, 1, 0); break;
        case PIXELS_RGB32: SPECIAL_FN(AT_Blit_0x4c0560, 1, 1); break;
        case PIXELS_BGR32: SPECIAL_FN(AT_Blit_0x4c0940, 1, 1); break;
        case PIXELS_ALPHA565: SPECIAL_FN(AT_Blit_0x4c0d10, 1, 1); break;
        case PIXELS_ALPHA555: SPECIAL_FN(AT_Blit_0x4ad0e0, 1, 1); break;
        case PIXELS_RGBA32: SPECIAL_FN(AT_Blit_0x4ba020, 1, 1); break;
        case PIXELS_BGRA32: SPECIAL_FN(AT_Blit_0x4ad580, 1, 1); break;
        }
        break;
    case PIXELS_BGRA32:
        switch (dst_format) {
        case PIXELS_565: SPECIAL_FN(AT_Blit_0x4b9470, 1, 1); break;
        case PIXELS_555: SPECIAL_FN(AT_Blit_0x4b98a0, 1, 1); break;
        case PIXELS_RGB24: SPECIAL_FN(AT_Blit_0x4b9cd0, 1, 0); break;
        case PIXELS_BGR24: SPECIAL_FN(AT_Blit_0x4c11b0, 1, 0); break;
        case PIXELS_RGB32: SPECIAL_FN(AT_Blit_0x4c1500, 1, 1); break;
        case PIXELS_BGR32: SPECIAL_FN(AT_Blit_0x4c18e0, 1, 1); break;
        case PIXELS_ALPHA565: SPECIAL_FN(AT_Blit_0x4c1cb0, 1, 1); break;
        case PIXELS_ALPHA555: SPECIAL_FN(AT_Blit_0x4c2160, 1, 1); break;
        case PIXELS_RGBA32: SPECIAL_FN(AT_Blit_0x4c2610, 1, 1); break;
        case PIXELS_BGRA32: SPECIAL_FN(AT_Blit_0x4ba020, 1, 1); break;
        }
        break;
    default:
        kind = 5;
        break;
    }

#undef PIXEL_FN
#undef SPECIAL_FN

    if (kind == 0) {
        CALL(Surface_Unlock, src);
        CALL(Surface_Unlock, self);
        return 2;
    }

    if (kind == 5) {
        CALL(Surface_Unlock, src);
        CALL(Surface_Unlock, self);
    } else if (kind == 3) {
        CALL_CDECL(fn, fn_arg1, (uint32_t)(uintptr_t)&src->ready, fn_arg3, (uint32_t)(uintptr_t)&self->ready,
                   (uint32_t)(uintptr_t)self, (uint32_t)x, (uint32_t)y, srcRect, sizePtr, clipRect);
    } else {
        uint8_t *dst_ready = &self->ready;
        uint8_t *src_ready = &src->ready;
        if (CALL(Blit_ClipSetup, (uint32_t)(uintptr_t)dst_ready, (uint32_t)(uintptr_t)src_ready, (uint32_t)x, (uint32_t)y,
                 (uint32_t)(uintptr_t)o, srcRect, sizePtr, clipRect) == 0) {
            if (kind == 1)
                Blit_Copy16(dst_ready, src_ready, o);
            else
                Blit_PerPixel(fn, dst_size, dst_ready, src_ready, o);
        }
    }

    CALL(Surface_Unlock, src);
    CALL(Surface_Unlock, self);
    return 0;
}
