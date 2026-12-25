#include "../types/card_album.h"
#include "../pictures.h"

/* draws a scroll bar: its two ends, lit when they're pointed at (pointed_part or reported_part),
 * and the handle, where value is one of maximum places */
GAME_FN(0x47d760, THISCALL, uint32_t, AlbumScrollBar_Draw, (AlbumScrollBar *self, uint32_t dst))
{
    /* the ScrollBar the AlbumScrollBar starts with, same layout as the one in the detail panel */
    DetailScrollBar *bar = (DetailScrollBar *)self->scroll_bar;
    if (!bar->shown)
        return 0;
#define OFFSET(i) ((int *)list->names)[(i) * 2 + 1]   /* 1000 times how far left, plus how far up */
    ImageList *list = &self->pictures.list;
    int x = bar->control.x + bar->control.origin_x;
    int y = bar->control.y + bar->control.origin_y;

    uint32_t pic = CALL(ImageList_Get, list, 0);
    DRAW_PICTURE(dst, pic, x, bar->arrow_length + y, 0);

    int i = (bar->pointed_part == -1) + (bar->reported_part == -1) + 4;
    int offset = OFFSET(i);
    pic = picture(list, &i);
    DRAW_PICTURE(dst, pic, x - offset / 1000, y - offset % 1000, 0);

    i = (bar->pointed_part == 1) + (bar->reported_part == 1) + 7;
    offset = OFFSET(i);
    pic = picture(list, &i);
    DRAW_PICTURE(dst, pic, x - offset / 1000, bar->arrow_length - offset % 1000 + bar->track_length + y, 0);

    int maximum = bar->maximum, value = bar->value, minimum = bar->minimum;
    i = (bar->pointed_part == 3) + (bar->reported_part == 3) + 1;
    int along = 8 - (maximum / 2 + value * 8) / maximum;
    int down;
    if (bar->drag_mode == 3)
        down = bar->drag_position;
    else
        down = ((maximum - minimum) / 2 + (bar->track_length - bar->knob_length) * (value - minimum)) / (maximum - minimum);
    offset = OFFSET(i);
    pic = picture(list, &i);
    DRAW_PICTURE(dst, pic, along - offset / 1000 + x, bar->arrow_length - offset % 1000 + down + y, 0);
    return 0;
}
