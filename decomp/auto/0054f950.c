#include "../types/surface.h"

/* one of four ways of drawing src onto dst, all or the part in rect */
static inline uint32_t DrawPart(uint32_t mode, uint32_t dst, uint32_t src, int32_t x, int32_t y, uint32_t *rect,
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

/* Draws random 4x2 specks of src over dst, more of them towards the right and the later */
GAME_FN(0x54f950, CDECLCALL, uint32_t, Wipe_RandomBlocks,
        (uint32_t dst, uint32_t src, int32_t offset_x, int32_t offset_y, int32_t progress, uint32_t mode,
         uint32_t extra, uint32_t last)) {
    if (progress <= 0)
        return 0;
    if (progress >= 0x100 && mode <= 3)
        return DrawPart(mode, dst, src, offset_x, offset_y, 0, extra, last);

    /* from here the width is kept in src's own slot */
    uint32_t source = src;
    int32_t height;
    uint32_t rect[4];
    VCALL(source, SURFACE_GET_SIZE, &src, &height);
    if (height <= 0)
        return 0;

    int32_t width = src;
    for (int32_t y = 0; y < height; y += 2) {
        for (int32_t x = 0; x < width; x += 4) {
            int32_t roll = CALL(Rand_Next) & 0xff;
            width = src;
            if (roll <= (x << 8) / width + (progress * 2 - 0x100)) {
                int32_t left = x < 0 ? 0 : x;
                int32_t top = y < 0 ? 0 : y;
                int32_t block_width = left + 4 > width ? width - left : 4;
                int32_t block_height = top + 2 > height ? height - top : 2;
                WIN32(SetRect, rect, left, top, left + block_width, top + block_height);
                DrawPart(mode, dst, source, left + offset_x, top + offset_y, rect, extra, last);
                width = src;
            }
        }
    }
    return 0;
}
