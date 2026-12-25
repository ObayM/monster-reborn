#include "../decomp.h"

static uint32_t read_u32(uint32_t addr) {
    return *(uint32_t *)(uintptr_t)addr;
}
static void write_u32(uint32_t addr, uint32_t val) {
    *(uint32_t *)(uintptr_t)addr = val;
}

/* Draws the source through a map of per pixel offsets. */
GAME_FN(0x4952d0, THISCALL, uint32_t, Canvas_DrawDistorted,
        (uint32_t self, uint32_t source, uint32_t map,
         uint32_t dst_x, uint32_t dst_y,
         uint32_t point, uint32_t clip_rect))
{
    uint32_t point_x, point_y;

    if (point == 0) {
        point_x = 0;
        point_y = 0;
    } else {
        point_x = read_u32(point);
        point_y = read_u32(point + 4);
    }

    if (CALL(Canvas_ClipBlit, self, source, dst_x, dst_y, point, 0, clip_rect) != 0)
        return 0;

    uint32_t dst_bottom = read_u32(self + 0x84);
    uint32_t dst_right = read_u32(self + 0x80);
    uint32_t dst_rows = read_u32(self + 0x20);
    uint32_t source_canvas = read_u32(source + 8);
    uint32_t src_rows = read_u32(source_canvas + 0x20);
    uint32_t dst_left = read_u32(self + 0x78);
    uint32_t src_left = read_u32(self + 0x68);
    uint32_t dst_top = read_u32(self + 0x7c);
    uint32_t src_top = read_u32(self + 0x6c);

    uint32_t map_data = CALL(DistortMap_GetData, map);

    uint32_t column_base = point_x - src_left;
    uint32_t row_base = point_y - src_top;

    uint32_t y = dst_top;
    if ((int32_t)y < (int32_t)dst_bottom) {
        uint32_t column_step = column_base << 3;
        uint32_t map_row = map_data + (row_base << 2);
        uint32_t dst_row_slot = dst_rows + (dst_top << 2);
        uint32_t rows_to_source = src_top - dst_top;
        uint32_t columns_to_source = src_left - dst_left;

        do {
            uint32_t dst_row = read_u32(dst_row_slot);
            uint32_t entry_ptr = read_u32(map_row) + column_step;

            uint32_t x = dst_left;
            if ((int32_t)x < (int32_t)dst_right) {
                do {
                    uint32_t offset_y = read_u32(entry_ptr + 4);
                    uint32_t src_y = offset_y + rows_to_source + y;
                    uint32_t offset_x = read_u32(entry_ptr);
                    uint32_t src_x = offset_x + columns_to_source + x;
                    uint32_t src_row = read_u32(src_rows + (src_y << 2));
                    uint32_t pixel = read_u32(src_row + (src_x << 2));

                    write_u32(dst_row + (x << 2), pixel);

                    entry_ptr += 8;
                    x++;
                } while ((int32_t)x < (int32_t)dst_right);
            }

            y++;
            dst_row_slot += 4;
            map_row += 4;
        } while ((int32_t)y < (int32_t)dst_bottom);
    }

    return 0;
}
