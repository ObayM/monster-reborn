#include "../decomp.h"

/* Draws a source object to a destination object, either directly or in randomized 4x2 blocks. */
GAME_FN(0x54f170, CDECLCALL, uint32_t, Wipe_SpecksFromTop,
        (uint32_t dst, uint32_t src, int32_t dst_x, int32_t dst_y,
         int32_t specks, uint32_t mode, uint32_t extra, uint32_t flags))
{
    if (specks <= 0) {
        return 0;
    }

    /* enough specks: draw the whole object once instead of in blocks */
    if (specks >= 256 && mode <= 3u) {
        uint32_t *vtbl = (uint32_t *)*(uint32_t *)dst;
        switch (mode) {
        case 0:
            return CALL_THIS(vtbl[3], dst, src, (uint32_t)dst_x, (uint32_t)dst_y, 0u, 0u, flags);
        case 1:
            return CALL_THIS(vtbl[2], dst, src, (uint32_t)dst_x, (uint32_t)dst_y, 0u, 0u, flags);
        case 2:
            return CALL_THIS(vtbl[8], dst, src, (uint32_t)dst_x, (uint32_t)dst_y, extra, 0u, 0u, flags);
        case 3:
            return CALL_THIS(vtbl[19], dst, src, (uint32_t)dst_x, (uint32_t)dst_y, 0u, 0u, flags);
        }
    }

    uint32_t dst_obj = dst;
    uint32_t src_obj = src;
    uint32_t got_width;

    {
        uint32_t *src_vtbl = (uint32_t *)*(uint32_t *)src_obj;
        /* the height comes back in src's slot */
        (void)CALL_THIS(src_vtbl[14], src_obj, &got_width, &src);
    }

    int32_t width = (int32_t)got_width;
    int32_t height = (int32_t)src;

    for (int32_t y = 0; y < height; y += 2) {
        for (int32_t x = 0; x < width; x += 4) {
            uint32_t r = CALL(Rand_Next);
            int32_t rlow = (int32_t)(r & 0xffu);
            int32_t numerator = (int32_t)(((uint32_t)height - (uint32_t)y - 1u) << 8);
            int32_t threshold = (int32_t)((uint32_t)(numerator / height) +
                                          (uint32_t)specks + (uint32_t)specks - 0x100u);

            /* the further down a block sits, the likelier it is skipped */
            if (rlow > threshold) {
                continue;
            }

            int32_t block_w = 4;
            int32_t block_h = 2;

            if (x + 4 > width) {
                block_w = width - x;
            }
            if (y + 2 > height) {
                block_h = height - y;
            }

            uint32_t rect[4];
            (void)WIN32(SetRect, rect, x, y, x + block_w, y + block_h);

            uint32_t dx = (uint32_t)x + (uint32_t)dst_x;
            uint32_t dy = (uint32_t)y + (uint32_t)dst_y;

            switch (mode) {
            case 0: {
                uint32_t *vtbl = (uint32_t *)*(uint32_t *)dst_obj;
                (void)CALL_THIS(vtbl[3], dst_obj, src_obj, dx, dy, rect, 0u, flags);
                break;
            }
            case 1: {
                uint32_t *vtbl = (uint32_t *)*(uint32_t *)dst_obj;
                (void)CALL_THIS(vtbl[2], dst_obj, src_obj, dx, dy, rect, 0u, flags);
                break;
            }
            case 2: {
                uint32_t *vtbl = (uint32_t *)*(uint32_t *)dst_obj;
                (void)CALL_THIS(vtbl[8], dst_obj, src_obj, dx, dy, extra, rect, 0u, flags);
                break;
            }
            case 3: {
                uint32_t *vtbl = (uint32_t *)*(uint32_t *)dst_obj;
                (void)CALL_THIS(vtbl[19], dst_obj, src_obj, dx, dy, rect, 0u, flags);
                break;
            }
            default:
                break;
            }
        }
    }

    return 0;
}
