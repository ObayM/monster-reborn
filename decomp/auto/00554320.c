#include "../decomp.h"

/* tile-drawing dispatch helper */
GAME_FN(0x554320, CDECLCALL, uint32_t, sub_554320,
        (uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4,
         uint32_t a5, uint32_t a6, uint32_t a7, uint32_t a8))
{
    int32_t size = (int32_t)a5;

    if (size <= 0) {
        return 0;
    }

    if (size >= 0x100 && a6 <= 3u) {
        uint32_t vtbl = *(uint32_t *)a1;

        switch (a6) {
        case 0:
            return CALL_THIS(*(uint32_t *)(vtbl + 0x0c), a1,
                             a2, a3, a4, 0u, 0u, a8);
        case 1:
            return CALL_THIS(*(uint32_t *)(vtbl + 0x08), a1,
                             a2, a3, a4, 0u, 0u, a8);
        case 2:
            return CALL_THIS(*(uint32_t *)(vtbl + 0x20), a1,
                             a2, a3, a4, a7, 0u, 0u, a8);
        case 3:
            return CALL_THIS(*(uint32_t *)(vtbl + 0x4c), a1,
                             a2, a3, a4, 0u, 0u, a8);
        default:
            break;
        }
    }

    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t *pArg1 = (uint32_t *)(frame + 0x24);
    uint32_t *pArg2 = (uint32_t *)(frame + 0x28);
    uint32_t *pArg5 = (uint32_t *)(frame + 0x34);
    uint32_t *pHeight = (uint32_t *)(frame + 0x04);
    uint32_t *pClipWidth = (uint32_t *)(frame + 0x08);
    uint32_t *pStep = (uint32_t *)(frame + 0x0c);
    uint32_t *pRect = (uint32_t *)(frame + 0x10);

    uint32_t source = a2;
    uint32_t source_vtbl = *(uint32_t *)source;
    CALL_THIS(*(uint32_t *)(source_vtbl + 0x38), source, pArg2, pHeight);

    int32_t width = (int32_t)*pArg2;
    int32_t height = (int32_t)*pHeight;
    int32_t step = size >> 6;

    *pStep = (uint32_t)step;
    *pArg5 = 0u;

    if (height <= 0) {
        return 0;
    }

    for (;;) {
        *pArg1 = 0u;

        if (width > 0) {
            for (;;) {
                int32_t xraw = (int32_t)*pArg1;
                int32_t x0 = (xraw < 0) ? 0 : xraw;
                int32_t step_now = (int32_t)*pStep;
                int32_t yraw = (int32_t)*pArg5;
                int32_t y0 = (yraw < 0) ? 0 : yraw;

                *pClipWidth = (uint32_t)step_now;

                int32_t clip_w = step_now;
                int32_t xplus = (int32_t)((uint32_t)x0 + (uint32_t)step_now);
                if (xplus > width) {
                    clip_w = (int32_t)((uint32_t)width - (uint32_t)x0);
                    *pClipWidth = (uint32_t)clip_w;
                }

                int32_t clip_h = step_now;
                int32_t yplus = (int32_t)((uint32_t)y0 + (uint32_t)step_now);
                if (yplus > height) {
                    clip_h = (int32_t)((uint32_t)height - (uint32_t)y0);
                }

                int32_t right = (int32_t)((uint32_t)x0 + (uint32_t)clip_w);
                int32_t bottom = (int32_t)((uint32_t)y0 + (uint32_t)clip_h);

                CALL_STD(GAME_VAR(uint32_t, 0x5da2ac), pRect,
                         (uint32_t)x0, (uint32_t)y0,
                         (uint32_t)right, (uint32_t)bottom);

                uint32_t call_x = (uint32_t)x0 + a3;
                uint32_t call_y = (uint32_t)y0 + a4;

                switch (a6) {
                case 0: {
                    uint32_t draw_vtbl = *(uint32_t *)a1;
                    CALL_THIS(*(uint32_t *)(draw_vtbl + 0x0c), a1,
                              source, call_x, call_y, pRect, 0u, a8);
                    break;
                }
                case 1: {
                    uint32_t draw_vtbl = *(uint32_t *)a1;
                    CALL_THIS(*(uint32_t *)(draw_vtbl + 0x08), a1,
                              source, call_x, call_y, pRect, 0u, a8);
                    break;
                }
                case 2: {
                    uint32_t draw_vtbl = *(uint32_t *)a1;
                    CALL_THIS(*(uint32_t *)(draw_vtbl + 0x20), a1,
                              source, call_x, call_y, a7, pRect, 0u, a8);
                    break;
                }
                case 3: {
                    uint32_t draw_vtbl = *(uint32_t *)a1;
                    CALL_THIS(*(uint32_t *)(draw_vtbl + 0x4c), a1,
                              source, call_x, call_y, pRect, 0u, a8);
                    break;
                }
                default:
                    break;
                }

                int32_t next_x = (int32_t)((uint32_t)*pArg1 + 4u);
                *pArg1 = (uint32_t)next_x;
                if (!(next_x < width)) {
                    break;
                }
            }
        }

        int32_t next_y = (int32_t)((uint32_t)*pArg5 + 4u);
        *pArg5 = (uint32_t)next_y;
        if (!(next_y < height)) {
            break;
        }
    }

    return 0;
}
