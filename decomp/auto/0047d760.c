#include "../types/card_album.h"
#include "../pictures.h"

/* draws a scroll bar: its two ends, lit when they're pointed at (pointed_part or reported_part),
 * and the handle, where value is one of maximum places */
GAME_FN(0x47d760, THISCALL, uint32_t, AlbumScrollBar_Draw, (AlbumScrollBar *self, uint32_t dst))
{
    /* the ScrollBar the AlbumScrollBar starts with, its layout not worked out here */
    uint8_t *bar = self->scroll_bar;
    if (!bar[0x3c])
        return 0;
#define OFFSET(i) FIELD(int, self->pictures.list.names, (i) * 8 + 4)   /* 1000 times how far left, plus how far up */
    ImageList *list = &self->pictures.list;
    int x = FIELD(int, bar, 0x18) + FIELD(int, bar, 0x14);
    int y = FIELD(int, bar, 0x20) + FIELD(int, bar, 0x1c);

    uint32_t pic = CALL(ImageList_Get, list, 0);
    DRAW_PICTURE(dst, pic, x, FIELD(int, bar, 0x44) + y, 0);

    int i = (FIELD(int, bar, 0x24) == -1) + (FIELD(int, bar, 0x28) == -1) + 4;
    int offset = OFFSET(i);
    pic = picture(list, &i);
    DRAW_PICTURE(dst, pic, x - offset / 1000, y - offset % 1000, 0);

    i = (FIELD(int, bar, 0x24) == 1) + (FIELD(int, bar, 0x28) == 1) + 7;
    offset = OFFSET(i);
    pic = picture(list, &i);
    DRAW_PICTURE(dst, pic, x - offset / 1000, FIELD(int, bar, 0x44) - offset % 1000 + FIELD(int, bar, 0x4c) + y, 0);

    int maximum = FIELD(int, bar, 0x5c), value = FIELD(int, bar, 0x54), minimum = FIELD(int, bar, 0x58);
    i = (FIELD(int, bar, 0x24) == 3) + (FIELD(int, bar, 0x28) == 3) + 1;
    int along = 8 - (maximum / 2 + value * 8) / maximum;
    int down;
    if (FIELD(int, bar, 0x2c) == 3)
        down = FIELD(int, bar, 0x30);
    else
        down = ((maximum - minimum) / 2 + (FIELD(int, bar, 0x4c) - FIELD(int, bar, 0x48)) * (value - minimum)) / (maximum - minimum);
    offset = OFFSET(i);
    pic = picture(list, &i);
    DRAW_PICTURE(dst, pic, along - offset / 1000 + x, FIELD(int, bar, 0x44) - offset % 1000 + down + y, 0);
    return 0;
}
