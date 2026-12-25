#include "../types/std.h"

/* the marks list a match screen keeps inside itself: which spots are taken and the entry drawn in each */
typedef struct Marks {
    uint32_t vtable;        /* 0x00 */
    uint8_t rest[0x24];     /* 0x04 */
    uint32_t *slots;        /* 0x28 */
    uint8_t tail[0x34];     /* 0x2c */
    uint32_t *entries;      /* 0x60  one 8-byte record per spot, the drawn object at +4 */
} Marks;

/* the display settings the match points at, only the alignment mode is used here */
typedef struct DisplaySettings {
    uint8_t pad[4];         /* 0x00 */
    uint32_t mode;          /* 0x04 */
} DisplaySettings;

/* Draws a mark: looks its spot up in the marks twice, frees the slot, aligns the position by the entry's
 * size as the display mode asks and calls a draw method on the first argument. */
GAME_FN(0x444540, THISCALL, uint32_t, Match_DrawMark,
        (uint8_t *self, uint32_t drawer, uint32_t spot_number, uint32_t x, uint32_t y, uint32_t extra))
{
    Marks *marks = (Marks *)(self + 0x1c);
    int32_t width = ORIG_STACK(int32_t, 0x10);
    int32_t height = ORIG_STACK(int32_t, 0x14);
    uint32_t draw_x, draw_y;
    uint32_t spot = spot_number;

    uint32_t *finder = FIELD(uint32_t *, self, 0x6c);
    VCALL(finder, 0, &spot);

    VCALL(marks, 0x8, spot, 0xffffffff);
    marks->slots[spot] = 0;

    void *entry = (void *)marks->entries[spot * 2 + 1];
    VCALL(entry, 0x38, &width, &height);

    uint32_t mode = FIELD(DisplaySettings *, self, 0x24)->mode;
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
    }

    uint32_t spot2 = spot_number;
    uint32_t *finder2 = FIELD(uint32_t *, self, 0x6c);
    VCALL(finder2, 0, &spot2);
    uint32_t index = spot2;

    VCALL(marks, 0x8, index, 0xffffffff);
    marks->slots[index] = 0;

    void *entry2 = (void *)marks->entries[index * 2 + 1];
    uint32_t drawer_vtable = FIELD(uint32_t, drawer, 0);

    if (extra != 0)
        return CALL_THIS(FIELD(uint32_t, drawer_vtable, 0xb0), drawer, entry2, draw_x, draw_y, extra, 0, 0, 0);
    return CALL_THIS(FIELD(uint32_t, drawer_vtable, 0x4c), drawer, entry2, draw_x, draw_y, 0, 0, 0);
}
