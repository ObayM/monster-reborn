#include "../decomp.h"

/* Draws a mark: looks its spot up in the marks twice, frees the slot, aligns the position by the entry's
 * size as the display mode asks and calls a draw method on the first argument. */
GAME_FN(0x444540, THISCALL, uint32_t, Match_DrawMark,
        (uint8_t *self, uint32_t drawer, uint32_t spot_number, uint32_t x, uint32_t y, uint32_t extra))
{
    uint8_t *marks = self + 0x1c;
    int32_t width = ORIG_STACK(int32_t, 0x10);
    int32_t height = ORIG_STACK(int32_t, 0x14);
    uint32_t spot, finder, vtable, method, slot_array, entry_array, entry, entry_vtable;
    uint32_t settings, mode, draw_x, draw_y;

    spot = spot_number;
    finder = FIELD(uint32_t, self, 0x6c);
    vtable = FIELD(uint32_t, (uint8_t *)finder, 0);
    method = FIELD(uint32_t, (uint8_t *)vtable, 0);
    CALL_THIS(method, (void *)finder, &spot);

    vtable = FIELD(uint32_t, marks, 0);
    method = FIELD(uint32_t, (uint8_t *)vtable, 0x8);
    CALL_THIS(method, marks, spot, 0xffffffff);

    slot_array = FIELD(uint32_t, marks, 0x28);
    FIELD(uint32_t, (uint8_t *)slot_array, spot * 4) = 0;

    entry_array = FIELD(uint32_t, marks, 0x60);
    entry = FIELD(uint32_t, (uint8_t *)entry_array, spot * 8 + 4);
    entry_vtable = FIELD(uint32_t, (uint8_t *)entry, 0);
    method = FIELD(uint32_t, (uint8_t *)entry_vtable, 0x38);
    CALL_THIS(method, (void *)entry, &width, &height);

    settings = FIELD(uint32_t, self, 0x24);
    mode = FIELD(uint32_t, (uint8_t *)settings, 4);
    draw_x = x;
    draw_y = y;
    switch (mode) {
    case 0:
        draw_x = x - (uint32_t)(width >> 1);
        draw_y = y - (uint32_t)(height >> 1);
        break;
    case 2:
        draw_x = x - (uint32_t)width;
        break;
    case 3:
        draw_y = y - (uint32_t)height;
        break;
    case 4:
        draw_x = x - (uint32_t)width;
        draw_y = y - (uint32_t)height;
        break;
    default:
        break;
    }

    {
        uint32_t spot2 = spot_number;
        uint32_t finder2 = FIELD(uint32_t, self, 0x6c);
        uint32_t vtable2 = FIELD(uint32_t, (uint8_t *)finder2, 0);
        uint32_t index, marks_vtable, slot_array2, entry_array2, entry2, drawer_vtable;

        CALL_THIS(FIELD(uint32_t, (uint8_t *)vtable2, 0), (void *)finder2, &spot2);
        index = spot2;

        marks_vtable = FIELD(uint32_t, marks, 0);
        CALL_THIS(FIELD(uint32_t, (uint8_t *)marks_vtable, 0x8), marks, index, 0xffffffff);

        slot_array2 = FIELD(uint32_t, marks, 0x28);
        FIELD(uint32_t, (uint8_t *)slot_array2, index * 4) = 0;

        entry_array2 = FIELD(uint32_t, marks, 0x60);
        entry2 = FIELD(uint32_t, (uint8_t *)entry_array2, index * 8 + 4);
        drawer_vtable = FIELD(uint32_t, (uint8_t *)drawer, 0);

        if (extra != 0) {
            return CALL_THIS(FIELD(uint32_t, (uint8_t *)drawer_vtable, 0xb0), (void *)drawer,
                             entry2, draw_x, draw_y, extra, 0, 0, 0);
        }
        return CALL_THIS(FIELD(uint32_t, (uint8_t *)drawer_vtable, 0x4c), (void *)drawer,
                         entry2, draw_x, draw_y, 0, 0, 0);
    }
}
