/* Wipes: ripples, rotations, noise tables */
#include "../types/surface.h"

/* calls two initialization helpers in sequence, tail-calling the second */
GAME_FN(0x558b00, CDECLCALL, uint32_t, WipeCosines_StaticInit, (void)) {
    CALL(WipeCosines_ConstructGlobal);
    guest_shift(4);   /* a jmp */
    return CALL(WipeCosines_AtExit);
}

/* zeroes the ready flag and the object pointer */
GAME_FN(0x558b10, CDECLCALL, void, WipeCosines_ConstructGlobal, (void)) {
    Wipe_CosinesReady = 0;
    Wipe_CosinesObject = 0;
}

/* registers WipeCosines_StaticDestruct with the C library's atexit */
GAME_FN(0x558b20, CDECLCALL, uint32_t, WipeCosines_AtExit, (void)) {
    return CALL(Exit_Register, AT_WipeCosines_StaticDestruct);
}

/* one-time cleanup, guarded by bit 0 of the shared static-init byte */
GAME_FN(0x558b30, THISCALL, void, WipeCosines_StaticDestruct, (void *self)) {
    uint8_t guard = Wipe_StaticInitFlags;

    if ((guard & 1) == 0) {
        uint8_t ready = Wipe_CosinesReady;

        Wipe_StaticInitFlags = guard | 1;
        if (ready != 0) {
            CALL(Mem_Free, Wipe_CosinesObject);
        }
    }
}

/* calls two initialization helpers in sequence, tail-calling the second */
GAME_FN(0x558b60, CDECLCALL, uint32_t, WipeNoise_StaticInit, (void)) {
    CALL(WipeNoise_ConstructGlobal);
    return CALL(WipeNoise_AtExit);
}

/* zeroes the ready flag and the noise buffer pointer */
GAME_FN(0x558b70, CDECLCALL, uint32_t, WipeNoise_ConstructGlobal, (void)) {
    Wipe_NoiseReady = 0;
    Wipe_Noise = 0;
    return 0;
}

/* registers WipeNoise_StaticDestruct with the C library's atexit */
GAME_FN(0x558b80, CDECLCALL, uint32_t, WipeNoise_AtExit, (void)) {
    return CALL(Exit_Register, AT_WipeNoise_StaticDestruct);
}

/* one-time cleanup, guarded by bit 1 of the shared static-init byte */
GAME_FN(0x558b90, THISCALL, void, WipeNoise_StaticDestruct, (void *self)) {
    uint8_t guard = Wipe_StaticInitFlags;

    if ((guard & 2) == 0) {
        Wipe_StaticInitFlags = guard | 2;
        if (Wipe_NoiseReady != 0) {
            CALL(Mem_Free, Wipe_Noise);
        }
    }
}

/* lazily initialises the cosines and noise tables if they are not built yet */
GAME_FN(0x558bc0, CDECLCALL, uint32_t, Wipe_EnsureTables, (void)) {
    if (Wipe_CosinesObject == 0) {
        CALL(WipeCosines_Create, ADDR(Wipe_CosinesReady));
    }
    if (Wipe_Noise == 0) {
        return CALL(WipeNoise_Create, ADDR(Wipe_NoiseReady));
    }
    return Wipe_Noise;
}

/* fills a 256-byte buffer with random bytes after seeding the RNG with 0 (srand(0)) */
GAME_FN(0x558bf0, THISCALL, uint32_t, Wipe_FillNoise, (uint8_t *self)) {
    CALL(Rand_SetSeed, 0);
    for (int32_t i = 0; i < 0x100; i++) {
        self[i] = (uint8_t)CALL(Rand_Next);
    }
    return (uint32_t)self;
}

/* arithmetic shift right by 8, written without relying on >> of a negative value */
static int32_t Sar8(int32_t v) {
    if (v >= 0) {
        return (int32_t)((uint32_t)v >> 8);
    }
    return (int32_t)~((uint32_t)(~v) >> 8);
}

/* the part of the original's frame this uses */
typedef struct ScatterFrame {
    int32_t unused_00;
    int32_t top;
    int32_t height;
    int32_t speck_width;
    int32_t width;
    int32_t speck_height;
    int32_t rect[4];
    int32_t unused_28[5];
    int32_t left;
} ScatterFrame;

/* one of four ways of drawing src onto dst, all or the part in rect */
static inline uint32_t DrawPart(uint32_t mode, void *dst, void *src, int32_t x, int32_t y, int32_t *rect,
                                uint32_t extra, uint32_t last) {
    switch (mode) {
    case 0:
        return VCALL(dst, SURFACE_DRAW, src, x, y, rect, 0, last);
    case 1:
        return VCALL(dst, SURFACE_COPY_KEYED, src, x, y, rect, 0, last);
    case 2:
        return VCALL(dst, 0x20, src, x, y, extra, rect, 0, last);
    case 3:
        return VCALL(dst, 0x4c, src, x, y, rect, 0, last);
    }
    return 0;
}

/* Draws src in 4x2 specks, each thrown off its place by random amounts that shrink as progress grows */
GAME_FN(0x558c20, CDECLCALL, uint32_t, Wipe_Scatter,
        (void *dst, void *src, int32_t offset_x, int32_t offset_y, int32_t progress, uint32_t mode, uint32_t extra,
         uint32_t last)) {
    if (progress <= 0)
        return 0;
    if (progress >= 0x100 && mode <= 3)
        return DrawPart(mode, dst, src, offset_x, offset_y, 0, extra, last);

    ScatterFrame *frame = (ScatterFrame *)guest_frame();

    VCALL(src, SURFACE_GET_SIZE, &frame->width, &frame->height);
    CALL(Wipe_EnsureTables);

    int32_t width = frame->width;
    int32_t height = frame->height;
    int32_t span = (int32_t)((uint32_t)width + (uint32_t)height);
    int32_t spread = span - Sar8((int32_t)((uint32_t)span * (uint32_t)progress));

    for (int32_t y = 0; y < height; y += 2) {
        for (int32_t x = 0; x < width; x += 4) {
            frame->speck_width = 4;
            frame->speck_height = 2;
            frame->left = x;
            frame->top = y;

            int32_t left = x;
            int32_t top = y;
            if (left < 0) {
                left = 0;
                frame->left = 0;
            }
            if (top < 0) {
                top = 0;
                frame->top = 0;
            }

            if (left + 4 > width)
                frame->speck_width = width - left;

            int32_t speck_height = top + 2 > height ? height - top : frame->speck_height;
            int32_t right = frame->speck_width + left;
            int32_t bottom = speck_height + top;

            WIN32(SetRect, frame->rect, left, top, right, bottom);

            if (mode <= 3) {
                uint8_t *noise = (uint8_t *)(uintptr_t)Wipe_Noise;
                uint32_t at = (uint32_t)x + (uint32_t)y;

                int32_t to_y = (int32_t)((uint32_t)Sar8((int32_t)((uint32_t)noise[(at + 1) & 0xff] * (uint32_t)spread)) +
                                          (uint32_t)top + (uint32_t)offset_y);
                int32_t to_x = (int32_t)((uint32_t)Sar8((int32_t)((uint32_t)noise[at & 0xff] * (uint32_t)spread)) +
                                          (uint32_t)left + (uint32_t)offset_x);

                DrawPart(mode, dst, src, to_x, to_y, frame->rect, extra, last);
            }
        }
    }

    return 0;
}

/* the original's stack frame, as far as this uses it */
typedef struct RotateFrame {
    uint32_t unused_00;
    int32_t height;         /* 0x04 */
    int32_t x;              /* 0x08 */
    int32_t y;              /* 0x0c */
    uint32_t scratch;       /* 0x10 */
    int32_t width;          /* 0x14 */
    int32_t *cos_x;         /* 0x18  into Math_Cosines */
    int32_t *cos_y;         /* 0x1c */
    uint32_t phase;         /* 0x20 */
    int32_t rect[4];        /* 0x24 */
    uint8_t unused_34[0x14];
    uint32_t turn;          /* 0x48 */
} RotateFrame;
_Static_assert(offsetof(RotateFrame, rect) == 0x24 && offsetof(RotateFrame, turn) == 0x48, "RotateFrame");

/* Draws the picture as 4x2 blocks moved out of place, less and less as progress grows. */
GAME_FN(0x55a0c0, CDECLCALL, uint32_t, Wipe_RotateBlocks,
        (uint32_t dst, uint32_t src, int32_t x, int32_t y, int32_t progress, uint32_t mode, uint32_t extra,
         uint32_t last)) {
    RotateFrame *frame = (RotateFrame *)guest_frame();

    if (progress <= 0)
        return 0;
    if (progress >= 0x100 && mode <= 3) {
        switch (mode) {
        case 0:
            return VCALL(dst, SURFACE_DRAW, src, x, y, 0, 0, last);
        case 1:
            return VCALL(dst, SURFACE_COPY_KEYED, src, x, y, 0, 0, last);
        case 2:
            return VCALL(dst, 0x20, src, x, y, extra, 0, 0, last);
        default:
            return VCALL(dst, 0x4c, src, x, y, 0, 0, last);
        }
    }

    VCALL(src, SURFACE_GET_SIZE, &frame->width, &frame->height);
    CALL(Wipe_EnsureTables);
    int32_t width = frame->width;
    int32_t height = frame->height;
    frame->y = 0;
    uint32_t sum = (uint32_t)width + height;
    frame->turn = sum - ((int32_t)(sum * progress) >> 8);
    frame->phase = (0x100 - progress) * 2;
    if (height <= 0)
        return 0;

    for (int32_t row = 0; row < height; row += 2, frame->y = row) {
        frame->x = 0;
        if (width > 0) {
            uint32_t phase = frame->phase;
            frame->cos_x = &Math_Cosines[phase >> 2 & 0x1ff];
            frame->cos_y = &Math_Cosines[(phase - 0x80) & 0x1ff];

            for (int32_t col = 0; col < width; col += 4, frame->x = col) {
                int32_t cos_x = *frame->cos_x;
                int32_t cos_y = *frame->cos_y;
                uint32_t moved_x = (uint32_t)(col - width / 2) * cos_x;
                uint32_t moved_y = (uint32_t)(row - height / 2) * cos_y;
                int32_t left = col < 0 ? 0 : col;
                int32_t top = row < 0 ? 0 : row;
                int32_t block_width = 4;
                if (left + 4 > width)
                    block_width = width - left;
                frame->scratch = block_width;
                int32_t block_height = 2;
                if (top + 2 > height)
                    block_height = height - top;
                WIN32(SetRect, frame->rect, left, top, left + block_width, top + block_height);

                if (mode <= 3) {
                    uint32_t vtbl = FIELD(uint32_t, dst, 0);
                    frame->scratch = vtbl;
                    uint32_t turn = frame->turn;
                    uint32_t draw_y = WIN32(MulDiv, turn, moved_y, 0x1000000) + top + y;
                    uint32_t draw_x = WIN32(MulDiv, turn, moved_x, 0x1000000) + left + x;

                    switch (mode) {
                    case 0:
                        CALL_THIS(FIELD(uint32_t, vtbl, SURFACE_DRAW), dst, src, draw_x, draw_y, frame->rect, 0,
                                  last);
                        break;
                    case 1:
                        CALL_THIS(FIELD(uint32_t, vtbl, SURFACE_COPY_KEYED), dst, src, draw_x, draw_y, frame->rect, 0,
                                  last);
                        break;
                    case 2:
                        CALL_THIS(FIELD(uint32_t, vtbl, 0x20), dst, src, draw_x, draw_y, extra, frame->rect, 0, last);
                        break;
                    default:
                        CALL_THIS(FIELD(uint32_t, vtbl, 0x4c), dst, src, draw_x, draw_y, frame->rect, 0, last);
                        break;
                    }
                }
            }
        }
    }
    return 0;
}

/* 16.16 fixed point product down to an integer (one is 0x10000 in the cosine table) */
static int32_t FixedMul(int32_t factor, int32_t value) {
    uint32_t product = (uint32_t)factor * (uint32_t)value;
    uint32_t whole = product >> 16;
    if (product & 0x80000000u)
        whole |= 0xffff0000u;
    return whole;
}

/* Draws the picture as 4x4 squares turned around its middle, less and less as progress grows. */
GAME_FN(0x55a7d0, CDECLCALL, uint32_t, Wipe_RotateSquares,
        (uint32_t dst, uint32_t src, int32_t x, int32_t y, int32_t progress, uint32_t mode, uint32_t extra,
         uint32_t last)) {
    int32_t width = 0;
    int32_t height = 0;

    if (progress <= 0)
        return 0;
    if (progress >= 0x100 && mode <= 3) {
        switch (mode) {
        case 0:
            return VCALL(dst, SURFACE_DRAW, src, x, y, 0, 0, last);
        case 1:
            return VCALL(dst, SURFACE_COPY_KEYED, src, x, y, 0, 0, last);
        case 2:
            return VCALL(dst, 0x20, src, x, y, extra, 0, 0, last);
        case 3:
            return VCALL(dst, 0x4c, src, x, y, 0, 0, last);
        }
    }

    VCALL(src, SURFACE_GET_SIZE, &width, &height);
    CALL(Wipe_EnsureTables);
    /* the turn left to draw, in 0x200ths of a full one */
    uint32_t angle = (0x100 - progress) * 2;
    if (height <= 0)
        return 0;

    for (int32_t tile_y = 0; tile_y < height; tile_y += 4) {
        if (width <= 0)
            continue;
        uint32_t sine_at = (angle - 0x80) & 0x1ff;
        uint32_t cosine_at = angle & 0x1ff;
        for (int32_t tile_x = 0; tile_x < width; tile_x += 4) {
            int32_t dx = tile_x - width / 2;
            int32_t dy = tile_y - height / 2;
            int32_t sine = Math_Cosines[sine_at];
            int32_t cosine = Math_Cosines[cosine_at];
            int32_t turned_y = FixedMul(cosine, dy) + FixedMul(sine, dx);
            int32_t turned_x = FixedMul(cosine, dx) - FixedMul(sine, dy);

            int32_t left = tile_x < 0 ? 0 : tile_x;
            int32_t top = tile_y < 0 ? 0 : tile_y;
            int32_t tile_width = 4;
            if (left + 4 > width)
                tile_width = width - left;
            int32_t tile_height = 4;
            if (top + 4 > height)
                tile_height = height - top;

            int32_t rect[4];
            WIN32(SetRect, rect, left, top, left + tile_width, top + tile_height);
            switch (mode) {
            case 0:
                VCALL(dst, SURFACE_DRAW, src, left - dx + turned_x + x, top - dy + turned_y + y, rect, 0, last);
                break;
            case 1:
                VCALL(dst, SURFACE_COPY_KEYED, src, left - dx + turned_x + x, top - dy + turned_y + y, rect, 0, last);
                break;
            case 2:
                VCALL(dst, 0x20, src, left - dx + turned_x + x, top - dy + turned_y + y, extra, rect, 0, last);
                break;
            case 3:
                VCALL(dst, 0x4c, src, left - dx + turned_x + x, top - dy + turned_y + y, rect, 0, last);
                break;
            }
        }
    }
    return 0;
}

/* the original's stack frame, as far as this uses it */
typedef struct RotateTiles_RotateFrame {
    uint8_t unused_00[0x0c];
    int32_t height;         /* 0x0c */
    uint32_t unused_10;
    int32_t width;          /* 0x14 */
    uint8_t unused_18[0x10];
    int32_t rect[4];        /* 0x28 */
    uint8_t unused_38[0x14];
    int32_t dy;             /* 0x4c */
} RotateTiles_RotateFrame;
_Static_assert(offsetof(RotateTiles_RotateFrame, rect) == 0x28 && offsetof(RotateTiles_RotateFrame, dy) == 0x4c, "RotateFrame");

/* the sine/cosine table Wipe_EnsureTables fills in, 512 fixed-point entries */
#define ROT_TABLE ((int32_t *)ADDR(Math_Cosines))

/* arithmetic shift right by 16 */
static int32_t Sar16(int32_t value)
{
    uint32_t bits = (uint32_t)value;
    return (int32_t)((bits >> 16) | (value < 0 ? 0xffff0000u : 0u));
}

/* Draws the picture as 8x8 tiles turned around its middle, less and less as progress grows. */
GAME_FN(0x55ab20, CDECLCALL, uint32_t, Wipe_RotateTiles,
        (uint32_t dst, uint32_t src, int32_t x, int32_t y,
         int32_t progress, uint32_t mode, uint32_t extra, uint32_t last))
{
    if (progress <= 0) {
        return 0;
    }

    /* past a quarter turn the whole surface is drawn in one call, no tiling */
    if (progress >= 0x100) {
        if (mode <= 3) {
            if (mode == 0) {
                return VCALL(dst, SURFACE_DRAW, src, x, y, 0, 0, last);
            }
            if (mode == 1) {
                return VCALL(dst, SURFACE_COPY_KEYED, src, x, y, 0, 0, last);
            }
            if (mode == 2) {
                return VCALL(dst, 0x20, src, x, y, extra, 0, 0, last);
            }
            return VCALL(dst, 0x4c, src, x, y, 0, 0, last);
        }
    }

    RotateTiles_RotateFrame *frame = (RotateTiles_RotateFrame *)guest_frame();
    VCALL(src, SURFACE_GET_SIZE, &frame->width, &frame->height);
    CALL(Wipe_EnsureTables);

    int32_t height = frame->height;
    uint32_t angle = (0x100u - (uint32_t)progress) * 2u;
    if (height <= 0) {
        return 0;
    }

    int32_t width = frame->width;
    if (width <= 0) {
        return 0;
    }

    for (int32_t outer = 0; outer < height; outer += 8) {
        uint32_t index_a = (angle - 0x80u) & 0x1ffu;
        uint32_t index_b = angle & 0x1ffu;

        for (int32_t inner = 0; inner < width; inner += 8) {
            int32_t u_off = inner - width / 2;
            int32_t v_off = outer - height / 2;

            int32_t rot_a = ROT_TABLE[index_a];
            int32_t rot_b = ROT_TABLE[index_b];
            frame->dy = v_off;

            int32_t delta_y = Sar16(rot_b * v_off) + Sar16(rot_a * u_off);
            int32_t delta_x = Sar16(rot_b * u_off) - Sar16(rot_a * v_off);

            int32_t u = inner;
            int32_t v = outer;
            int32_t tile_width = 8;
            int32_t tile_height = 8;

            if (u < 0) u = 0;
            if (v < 0) v = 0;

            if (u + 8 > width) {
                tile_width = width - u;
            }
            if (v + 8 > height) {
                tile_height = height - v;
            }

            WIN32(SetRect, frame->rect, u, v, u + tile_width, v + tile_height);

            if (mode <= 3) {
                int32_t saved_v_off = frame->dy;
                int32_t draw_x = x + u - u_off + delta_x;
                int32_t draw_y = y + v - saved_v_off + delta_y;
                if (mode == 0) {
                    VCALL(dst, SURFACE_DRAW, src, draw_x, draw_y, frame->rect, 0, last);
                } else if (mode == 1) {
                    VCALL(dst, SURFACE_COPY_KEYED, src, draw_x, draw_y, frame->rect, 0, last);
                } else if (mode == 2) {
                    VCALL(dst, 0x20, src, draw_x, draw_y, extra, frame->rect, 0, last);
                } else {
                    VCALL(dst, 0x4c, src, draw_x, draw_y, frame->rect, 0, last);
                }
            }
        }
    }

    return 0;
}

/* one of four ways of drawing src onto dst, all or the part in rect */
/* the part of the original's frame this uses */
typedef struct BarFrame {
    int32_t unused_00;
    int32_t width;
    int32_t noise_row;
    int32_t height;
    int32_t top;
    int32_t bar_width;
    int32_t rect[4];
    int32_t unused_28;
    int32_t x;
} BarFrame;

/* Opens src over dst in 16 pixel wide bars that grow downward, each column starting at a random time */
GAME_FN(0x55b6b0, CDECLCALL, uint32_t, Wipe_RandomBars,
        (uint32_t dst, uint32_t src, uint32_t offset_x, uint32_t offset_y, int32_t progress, uint32_t mode,
         uint32_t extra, uint32_t last)) {
    if (progress <= 0)
        return 0;
    if (progress >= 0x100 && mode <= 3)
        return DrawPart(mode, (void *)dst, (void *)src, offset_x, offset_y, 0, extra, last);

    BarFrame *frame = (BarFrame *)guest_frame();
    VCALL(src, SURFACE_GET_SIZE, &frame->width, &frame->height);
    CALL(Wipe_EnsureTables);

    int32_t height = frame->height;
    frame->top = 0;
    if (height <= 0)
        return 0;

    int32_t width = frame->width;
    frame->noise_row = 0;
    for (;;) {
        frame->x = 0;
        if (width > 0) {
            int32_t x = 0;
            do {
                int32_t noise_row = frame->noise_row;
                frame->bar_width = noise_row;
                uint32_t noise = ((uint8_t *)Wipe_Noise)[((uint32_t)(x >> 3) + noise_row) & 0xff];
                int32_t size = (int32_t)((uint32_t)((int32_t)((noise >> 1) + progress) >> 3) - 16);
                if (size > 0) {
                    if (size > 16)
                        size = 16;
                    int32_t top = frame->top;
                    frame->bar_width = 16;
                    int32_t left = x < 0 ? 0 : x;
                    if (frame->noise_row < 0)
                        top = 0;
                    int32_t bar_width = left + 16 <= width ? frame->bar_width : width - left;
                    int32_t bottom = top + size <= height ? top + size : height;
                    WIN32(SetRect, frame->rect, left, top, bar_width + left, bottom);
                    if (mode <= 3)
                        DrawPart(mode, (void *)dst, (void *)src, left + offset_x, top - size + offset_y + 16,
                                 frame->rect, extra, last);
                }
                width = frame->width;
                x = frame->x + 16;
                frame->x = x;
            } while (x < width);
        }

        int32_t next_top = frame->top + 16;
        int32_t next_row = frame->noise_row + 0xd0;
        height = frame->height;
        frame->top = next_top;
        frame->noise_row = next_row;
        if (!(next_top < height))
            break;
    }
    return 0;
}

/* Draws a source surface, either directly for large sizes or tiled in 4x4 cells with noise offsets */
GAME_FN(0x55b990, CDECLCALL, uint32_t, Wipe_ShiftedTiles,
        (void *dest, void *src, uint32_t drawX, uint32_t drawY,
         int32_t size, uint32_t mode, uint32_t extra, uint32_t userData))
{
    if (size <= 0)
        return 0;

    /* sizes from 256 up are drawn whole, the noise offsets would be too small to matter */
    if (size >= 0x100 && mode <= 3) {
        switch (mode) {
        case 0:
            return VCALL(dest, 0x0c, src, drawX, drawY, 0, 0, userData);
        case 1:
            return VCALL(dest, 0x08, src, drawX, drawY, 0, 0, userData);
        case 2:
            return VCALL(dest, 0x20, src, drawX, drawY, extra, 0, 0, userData);
        case 3:
            return VCALL(dest, 0x4c, src, drawX, drawY, 0, 0, userData);
        }
    }

    uint8_t *frame = (uint8_t *)guest_frame();
    int32_t *widthOut = (int32_t *)(frame + 0x04);
    int32_t *curY = (int32_t *)(frame + 0x08);
    int32_t *heightOut = (int32_t *)(frame + 0x0c);
    int32_t *shrinkSlot = (int32_t *)(frame + 0x10);
    int32_t *cellWSlot = (int32_t *)(frame + 0x14);
    int32_t *noiseRowX = (int32_t *)(frame + 0x18);
    int32_t *noiseRowY = (int32_t *)(frame + 0x1c);
    void *rect = frame + 0x20;
    int32_t *yoffSlot = (int32_t *)(frame + 0x34);
    int32_t *curX = (int32_t *)(frame + 0x44);

    VCALL(src, 0x38, widthOut, heightOut);
    CALL(Wipe_EnsureTables);

    int32_t height = *heightOut;
    int32_t shrink = (size >> 1) + 1;

    *curY = 0;
    *shrinkSlot = shrink;

    if (height <= 0)
        return 0;

    for (;;) {
        int32_t width = *widthOut;

        *curX = 0;

        if (width > 0) {
            int32_t row = *curY >> 2;

            *noiseRowX = row * 13;
            *noiseRowY = row * 19;

            int32_t x = 0;
            while (x < width) {
                int32_t cell = x >> 2;
                int32_t divisor = *shrinkSlot;
                uint8_t *noise = (uint8_t *)Wipe_Noise;

                int32_t xoff = ((int32_t)noise[((uint32_t)*noiseRowX + (uint32_t)cell) & 0xff] - 0x80) / divisor;
                int32_t yoff = ((int32_t)noise[((uint32_t)*noiseRowY + (uint32_t)cell) & 0xff] - 0x80) / divisor;

                *yoffSlot = yoff;

                int32_t top = *curY;
                int32_t left = x;
                if (left < 0)
                    left = 0;
                if (top < 0)
                    top = 0;

                int32_t cellW = 4;
                *cellWSlot = cellW;
                if (left + cellW > width) {
                    cellW = width - left;
                    *cellWSlot = cellW;
                }

                int32_t cellH = 4;
                if (top + cellH > *heightOut)
                    cellH = *heightOut - top;

                WIN32(SetRect, rect, left, top, left + cellW, top + cellH);

                if (mode <= 3) {
                    uint32_t px = (uint32_t)left + (uint32_t)xoff + drawX;
                    uint32_t py = (uint32_t)top + (uint32_t)yoff + drawY;

                    switch (mode) {
                    case 0:
                        VCALL(dest, 0x0c, src, px, py, rect, 0, userData);
                        break;
                    case 1:
                        VCALL(dest, 0x08, src, px, py, rect, 0, userData);
                        break;
                    case 2:
                        VCALL(dest, 0x20, src, px, py, extra, rect, 0, userData);
                        break;
                    case 3:
                        VCALL(dest, 0x4c, src, px, py, rect, 0, userData);
                        break;
                    }
                }

                x += 4;
                *curX = x;
            }
        }

        int32_t nextY = *curY + 4;
        *curY = nextY;
        if (nextY >= *heightOut)
            break;
    }

    return 0;
}

/* resets a holder: frees the old object if one was held, then allocates and constructs a new one */
GAME_FN(0x55bfa0, THISCALL, void, WipeCosines_Create, (uint8_t *holder)) {
    uint8_t had = holder[0];
    holder[0] = 0;
    if (had != 0) {
        uint32_t old = FIELD(uint32_t, holder, 4);
        FIELD(uint32_t, holder, 4) = 0;
        CALL(Mem_Free, old);
    } else {
        FIELD(uint32_t, holder, 4) = 0;
    }
    uint32_t obj = CALL(Mem_Alloc, 1);
    if (obj != 0) {
        obj = CALL(Cosines_Init, obj);
    }
    FIELD(uint32_t, holder, 4) = obj;
    holder[0] = 1;
}

/* the holder: a flag saying an object is there, and the object itself */
typedef struct WipeNoise {
    uint8_t filled;         /* 0x00 */
    uint8_t *noise;         /* 0x04 */
} WipeNoise;

/* Frees the noise if it was there, then makes 0x100 bytes of it again. */
GAME_FN(0x55c020, THISCALL, void, WipeNoise_Create, (WipeNoise *self))
{
    uint8_t filled = self->filled;
    self->filled = 0;
    if (filled) {
        uint8_t *old = self->noise;
        self->noise = NULL;
        CALL(Mem_Free, old);
    } else {
        self->noise = NULL;
    }

    uint8_t *mem = (uint8_t *)CALL(Mem_Alloc, 0x100);
    if (!mem) {
        self->filled = 1;
        self->noise = NULL;
        return;
    }
    self->noise = (uint8_t *)CALL(Wipe_FillNoise, mem);
    self->filled = 1;
}
