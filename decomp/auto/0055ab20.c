#include "../decomp.h"

/* the sine/cosine table Wipe_EnsureTables fills in, 512 fixed-point entries */
#define ROT_TABLE ((int32_t *)ADDR(Math_Cosines))

/* arithmetic shift right by 16 */
static int32_t Sar16(int32_t value)
{
    uint32_t bits = (uint32_t)value;
    return (int32_t)((bits >> 16) | (value < 0 ? 0xffff0000u : 0u));
}

/* draws a rotated/clipped source surface through the destination object's vtable */
GAME_FN(0x55ab20, CDECLCALL, uint32_t, Wipe_RotateTiles,
        (uint32_t *dst, uint32_t *src, int32_t x, int32_t y,
         int32_t angle, int32_t mode, int32_t extra, int32_t arg8))
{
    if (angle <= 0) {
        return 0;
    }

    /* past a quarter turn the whole surface is drawn in one call, no tiling */
    if (angle >= 256) {
        uint32_t draw_mode = (uint32_t)mode;
        if (draw_mode <= 3u) {
            uint32_t *vt = (uint32_t *)*dst;
            if (draw_mode == 0u) {
                return CALL_THIS(vt[0x0c / 4], dst, src, x, y, 0, 0, arg8);
            }
            if (draw_mode == 1u) {
                return CALL_THIS(vt[0x08 / 4], dst, src, x, y, 0, 0, arg8);
            }
            if (draw_mode == 2u) {
                return CALL_THIS(vt[0x20 / 4], dst, src, x, y, extra, 0, 0, arg8);
            }
            return CALL_THIS(vt[0x4c / 4], dst, src, x, y, 0, 0, arg8);
        }
    }

    uint8_t *frame = (uint8_t *)guest_frame();

    uint32_t *src_vt = (uint32_t *)*src;
    CALL_THIS(src_vt[0x38 / 4], src, frame + 0x14, frame + 0x0c);
    CALL(Wipe_EnsureTables);

    int32_t outer_count = *(int32_t *)(frame + 0x0c);
    uint32_t base_index = (0x100u - (uint32_t)angle) * 2u;
    if (outer_count <= 0) {
        return 0;
    }

    int32_t inner_count = *(int32_t *)(frame + 0x14);
    if (inner_count <= 0) {
        return 0;
    }

    for (int32_t outer = 0; outer < outer_count;
         outer = (int32_t)((uint32_t)outer + 8u)) {
        uint32_t index_a = (base_index - 0x80u) & 0x1ffu;
        uint32_t index_b = base_index & 0x1ffu;

        for (int32_t inner = 0; inner < inner_count;
             inner = (int32_t)((uint32_t)inner + 8u)) {
            int32_t u_off = inner - inner_count / 2;
            int32_t v_off = outer - outer_count / 2;

            int32_t rot_a = ROT_TABLE[index_a];
            int32_t rot_b = ROT_TABLE[index_b];
            *(int32_t *)(frame + 0x4c) = v_off;

            int32_t a_u = (int32_t)((uint32_t)rot_a * (uint32_t)u_off);
            int32_t a_v = (int32_t)((uint32_t)rot_a * (uint32_t)v_off);
            int32_t b_v = (int32_t)((uint32_t)rot_b * (uint32_t)v_off);
            int32_t b_u = (int32_t)((uint32_t)rot_b * (uint32_t)u_off);

            int32_t delta_y = (int32_t)((uint32_t)Sar16(b_v) +
                                       (uint32_t)Sar16(a_u));
            int32_t delta_x = (int32_t)((uint32_t)Sar16(b_u) -
                                       (uint32_t)Sar16(a_v));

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
            WIN32(SetRect, rect, u, v,
                  (int32_t)((uint32_t)u + (uint32_t)width),
                  (int32_t)((uint32_t)v + (uint32_t)height));

            uint32_t draw_mode = (uint32_t)mode;
            if (draw_mode <= 3u) {
                int32_t saved_v_off = *(int32_t *)(frame + 0x4c);
                int32_t draw_x = (int32_t)((uint32_t)x + (uint32_t)u -
                                           (uint32_t)u_off + (uint32_t)delta_x);
                int32_t draw_y = (int32_t)((uint32_t)y + (uint32_t)v -
                                           (uint32_t)saved_v_off + (uint32_t)delta_y);
                uint32_t *vt = (uint32_t *)*dst;

                if (draw_mode == 0u) {
                    CALL_THIS(vt[0x0c / 4], dst, src, draw_x, draw_y, rect, 0, arg8);
                } else if (draw_mode == 1u) {
                    CALL_THIS(vt[0x08 / 4], dst, src, draw_x, draw_y, rect, 0, arg8);
                } else if (draw_mode == 2u) {
                    CALL_THIS(vt[0x20 / 4], dst, src, draw_x, draw_y, extra, rect, 0, arg8);
                } else {
                    CALL_THIS(vt[0x4c / 4], dst, src, draw_x, draw_y, rect, 0, arg8);
                }
            }
        }
    }

    return 0;
}
