#include "../types/duel_list.h"
#include "../types/surface.h"

/* where the knob sits on a track of this width: the dragged spot, or the value scaled and rounded */
static int32_t ScrollBar_KnobPosition(ScrollBar *self, int32_t width)
{
    if (self->drag_mode == 3) {
        return self->drag_position;
    }
    int32_t range = self->maximum - self->minimum;
    return (range / 2 + (self->value - self->minimum) * width) / range;
}

/* the picture's offset, x * 1000 + y */
static int32_t ScrollBar_PictureOffset(ScrollBar *self, uint32_t index)
{
    return FIELD(int32_t, self->pictures.list.names, index * 8 + 4);
}

/* index is read again after each call, those calls may change it */
static void *ScrollBar_Picture(ScrollBar *self, uint32_t *index)
{
    void *shared = self->pictures.list.ref.obj;
    VCALL(shared, 0x00, index);
    VCALL(&self->pictures, 0x08, *index, 0xffffffff);
    FIELD(uint32_t *, self, 0x8c)[*index] = 0;
    return ((OwnedPtr *)self->pictures.list.images.first)[*index].ptr;
}

/* draws a slider: the bar, its knob (a turning one in style 1) and the two arrow buttons */
GAME_FN(0x43bde0, THISCALL, uint32_t, ScrollBar_Draw, (ScrollBar *self, uint32_t target))
{
    if (!self->shown) {
        return 0;
    }

    uint32_t left = self->control.x + self->control.origin_x;
    uint32_t top = self->control.y + self->control.origin_y;

    int32_t width, height;
    uint32_t bar = CALL(ImageList_Get, &self->pictures, 0);
    VCALL(bar, SURFACE_GET_SIZE, &width, &height);
    bar = CALL(ImageList_Get, &self->pictures, 0);
    VCALL(target, 0x4c, bar, self->control.origin_x - width / 2, top, 0, 0, 0);

    uint32_t style = self->style;
    if (style == 1) {
        int32_t knob_width, knob_height;
        uint32_t knob = CALL(ImageList_Get, &self->pictures, 1);
        VCALL(knob, SURFACE_GET_SIZE, &knob_width, &knob_height);

        int32_t track = self->track_width - self->knob_width;
        int32_t half = track / 2;
        int32_t from_middle = ScrollBar_KnobPosition(self, track) - half;
        int32_t turn = (from_middle << 7) / half;
        int32_t bob = (Math_Cosines[turn & 0x1ff] << 3) >> 16;
        int32_t position = ScrollBar_KnobPosition(self, track);

        knob = CALL(ImageList_Get, &self->pictures, 1);
        uint32_t x = self->knob_width / 2 + position + left + self->arrow_width;
        CALL(Sprite_DrawRotScaled, target, knob, x, bob + top + 0x3d, from_middle / -14, 0x10000, 0x10000, 0);
    } else {
        uint32_t clip[4];
        clip[0] = 0;
        clip[1] = 0;
        clip[2] = self->track_width + left + self->arrow_width;
        clip[3] = 600;
        uint32_t *rect = style == 6 ? clip : NULL;

        int32_t offset = ScrollBar_PictureOffset(self, 1);
        int32_t position = ScrollBar_KnobPosition(self, self->track_width - self->knob_width);
        uint32_t index = 1;
        void *knob = ScrollBar_Picture(self, &index);

        uint32_t x = position - offset / 1000 + left + self->arrow_width;
        VCALL(target, 0x4c, knob, x, top - offset % 1000, 0, 0, rect);
    }

    /* the left arrow, lit while hovered or held */
    uint32_t index = ((self->reported_part == -1) + (self->pointed_part == -1)) * 2 + 2;
    int32_t offset = ScrollBar_PictureOffset(self, index);
    void *arrow = ScrollBar_Picture(self, &index);
    VCALL(target, 0x4c, arrow, left - offset / 1000, top - offset % 1000, 0, 0, 0);

    index = ((self->reported_part == 1) + (self->pointed_part == 1)) * 2 + 3;
    offset = ScrollBar_PictureOffset(self, index);
    arrow = ScrollBar_Picture(self, &index);
    uint32_t x = left - offset / 1000 + self->track_width + self->arrow_width;
    VCALL(target, 0x4c, arrow, x, top - offset % 1000, 0, 0, 0);

    return 0;
}
