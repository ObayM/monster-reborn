#include "../decomp.h"

/* draws a rotated/clipped source surface through the destination object's vtable */
static int32_t Sar16_55ab20(int32_t x)
{
    uint32_t u = (uint32_t)x;
    return (int32_t)((u >> 16) | (x < 0 ? 0xffff0000u : 0u));
}

GAME_FN(0x55ab20, CDECLCALL, uint32_t, DrawRotated_55ab20,
        (uint32_t *dst, uint32_t *src, int32_t x, int32_t y,
         int32_t angle, int32_t mode, int32_t extra, int32_t arg8))
{
    if (angle <= 0) {
        return 0;
    }

    if (angle >= 256) {
        uint32_t m = (uint32_t)mode;
        if (m <= 3u) {
            uint32_t *vt = (uint32_t *)*dst;
            if (m == 0u) {
                return CALL_THIS(vt[0x0c / 4], dst, src, x, y, 0, 0, arg8);
            }
            if (m == 1u) {
                return CALL_THIS(vt[0x08 / 4], dst, src, x, y, 0, 0, arg8);
            }
            if (m == 2u) {
                return CALL_THIS(vt[0x20 / 4], dst, src, x, y, extra, 0, 0, arg8);
            }
            return CALL_THIS(vt[0x4c / 4], dst, src, x, y, 0, 0, arg8);
        }
    }

    uint8_t *frame = (uint8_t *)guest_frame();

    uint32_t *src_vt = (uint32_t *)*src;
    CALL_THIS(src_vt[0x38 / 4], src, frame + 0x14, frame + 0x0c);
    CALL_CDECL(0x558bc0);

    int32_t outer_count = *(int32_t *)(frame + 0x0c);
    uint32_t uVar4 = ((uint32_t)0x100u - (uint32_t)angle) * 2u;
    if (outer_count <= 0) {
        return 0;
    }

    int32_t inner_count = *(int32_t *)(frame + 0x14);
    if (inner_count <= 0) {
        return 0;
    }

    for (int32_t outer = 0; outer < outer_count;
         outer = (int32_t)((uint32_t)outer + 8u)) {
        uint32_t idxA = (uVar4 - 0x80u) & 0x1ffu;
        uint32_t idxB = uVar4 & 0x1ffu;

        for (int32_t inner = 0; inner < inner_count;
             inner = (int32_t)((uint32_t)inner + 8u)) {
            int32_t u_off = inner - inner_count / 2;
            int32_t v_off = outer - outer_count / 2;

            int32_t A = ((int32_t *)0x00a52ee8)[idxA];
            int32_t B = ((int32_t *)0x00a52ee8)[idxB];
            *(int32_t *)(frame + 0x4c) = v_off;

            int32_t au = (int32_t)((uint32_t)A * (uint32_t)u_off);
            int32_t av = (int32_t)((uint32_t)A * (uint32_t)v_off);
            int32_t bv = (int32_t)((uint32_t)B * (uint32_t)v_off);
            int32_t bu = (int32_t)((uint32_t)B * (uint32_t)u_off);

            int32_t rA = (int32_t)((uint32_t)Sar16_55ab20(bv) +
                                   (uint32_t)Sar16_55ab20(au));
            int32_t rB = (int32_t)((uint32_t)Sar16_55ab20(bu) -
                                   (uint32_t)Sar16_55ab20(av));

            int32_t u = inner;
            int32_t v = outer;
            int32_t width = 8;
            int32_t height = 8;

            if (u < 0) u = 0;
            if (v < 0) v = 0;

            if ((int32_t)((uint32_t)u + 8u) > inner_count) {
                width = inner_count - u;
            }
            if ((int32_t)((uint32_t)v + 8u) > outer_count) {
                height = outer_count - v;
            }

            uint8_t *rect = frame + 0x28;
            CALL_STD(GAME_VAR(uint32_t, 0x5da2ac), rect, u, v,
                     (int32_t)((uint32_t)u + (uint32_t)width),
                     (int32_t)((uint32_t)v + (uint32_t)height));

            uint32_t m = (uint32_t)mode;
            if (m <= 3u) {
                int32_t saved_v_off = *(int32_t *)(frame + 0x4c);
                int32_t xdraw = (int32_t)((uint32_t)x + (uint32_t)u -
                                          (uint32_t)u_off + (uint32_t)rB);
                int32_t ydraw = (int32_t)((uint32_t)y + (uint32_t)v -
                                          (uint32_t)saved_v_off + (uint32_t)rA);
                uint32_t *vt = (uint32_t *)*dst;

                if (m == 0u) {
                    CALL_THIS(vt[0x0c / 4], dst, src, xdraw, ydraw, rect, 0, arg8);
                } else if (m == 1u) {
                    CALL_THIS(vt[0x08 / 4], dst, src, xdraw, ydraw, rect, 0, arg8);
                } else if (m == 2u) {
                    CALL_THIS(vt[0x20 / 4], dst, src, xdraw, ydraw, extra, rect, 0, arg8);
                } else {
                    CALL_THIS(vt[0x4c / 4], dst, src, xdraw, ydraw, rect, 0, arg8);
                }
            }
        }
    }

    return 0;
}
