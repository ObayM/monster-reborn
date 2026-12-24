#include "../pictures.h"

/* draws a scroll bar: its two ends, lit when they're pointed at (0x24 or 0x28), and the handle, where 0x54 is of 0x5c places */
GAME_FN(0x47d760, THISCALL, uint32_t, DrawScrollBar_47d760, (uint8_t *self, uint32_t dst))
{
    if (!self[0x3c]) return 0;
    uint8_t *list = self + 0x64;
    int x = FIELD(int, self, 0x18) + FIELD(int, self, 0x14), y = FIELD(int, self, 0x20) + FIELD(int, self, 0x1c), i;
    uint32_t pic = CALL_THIS(0x417f40, list, 0);
    DRAW_PICTURE(dst, pic, x, FIELD(int, self, 0x44) + y, 0);

#define OFFSET(i) FIELD(int, FIELD(uint32_t, self, 0x6c), (i) * 8 + 4)   /* 1000 times how far left, plus how far up */
    i = (FIELD(int, self, 0x24) == -1) + (FIELD(int, self, 0x28) == -1) + 4;
    int offset = OFFSET(i);
    pic = picture(list, &i);
    DRAW_PICTURE(dst, pic, x - offset / 1000, y - offset % 1000, 0);

    i = (FIELD(int, self, 0x24) == 1) + (FIELD(int, self, 0x28) == 1) + 7;
    offset = OFFSET(i);
    pic = picture(list, &i);
    DRAW_PICTURE(dst, pic, x - offset / 1000, FIELD(int, self, 0x44) - offset % 1000 + FIELD(int, self, 0x4c) + y, 0);

    int n = FIELD(int, self, 0x5c), at = FIELD(int, self, 0x54), seen = FIELD(int, self, 0x58), down;
    i = (FIELD(int, self, 0x24) == 3) + (FIELD(int, self, 0x28) == 3) + 1;
    int along = 8 - (n / 2 + at * 8) / n;
    if (FIELD(int, self, 0x2c) == 3) down = FIELD(int, self, 0x30);
    else down = ((n - seen) / 2 + (FIELD(int, self, 0x4c) - FIELD(int, self, 0x48)) * (at - seen)) / (n - seen);
    offset = OFFSET(i);
    pic = picture(list, &i);
    DRAW_PICTURE(dst, pic, along - offset / 1000 + x, FIELD(int, self, 0x44) - offset % 1000 + down + y, 0);
    return 0;
}
