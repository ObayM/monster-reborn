#include "../types/asset_list.h"
#include "../pictures.h"
#include "../types/screen.h"

/* ImageList_Get written out in steps: has the picture loaded, then notes that it was just used */
static inline int32_t Layout_Load(Layout *layout, void *loader, int32_t *index) {
    VCALL(loader, 0, index);
    VCALL(layout, ASSETLIST_USE, *index, -1);
    return *index;
}

static inline void Layout_Touch(Layout *layout, int32_t index) {
    ((int32_t *)((AssetList *)layout)->age.data)[index] = 0;
}

static inline Surface *Layout_Image(Layout *layout, int32_t index) {
    return ((OwnedPtr *)layout->list.images.first)[index].ptr;
}

/* Draws the two arrows and the knob. The layout's names 10 and 11 hold positions as x * 1000 + y */
GAME_FN(0x48bd00, THISCALL, uint32_t, VolumeSlider_Draw, (VolumeSlider *self, Surface *target)) {
    /* on the original's stack */
    struct {
        int32_t position;
        int32_t knob;
        int32_t left, top, right, bottom; /* the part of the picture to draw */
        int32_t unused;
        int32_t picture;
    } *frame = (void *)(uintptr_t)(guest_frame() + 0x10);

    if (!self->shown)
        return 0;

    Layout *pictures = (Layout *)self->pictures;
    int32_t position = ((AssetList *)pictures)->entries[10].priority;
    int32_t part = self->reported_part;
    frame->position = position;
    if (part == -1 || self->pointed_part == -1) {
        frame->picture = 10;
        frame->left = 0;
        frame->top = 0;
        int32_t arrow_width = self->arrow_width;
        frame->right = arrow_width;
        frame->bottom = arrow_width;
        int32_t picture = Layout_Load(pictures, pictures->list.ref.obj, &frame->picture);
        Layout_Touch(pictures, picture);
        frame->knob = target->vtbl;
        VCALL(target, 0x4c, Layout_Image(pictures, picture), position / 1000, position % 1000, &frame->left, 0, 0);
    }

    pictures = (Layout *)self->pictures;
    position = ((AssetList *)pictures)->entries[11].priority;
    part = self->reported_part;
    frame->position = position;
    if (part == 1 || self->pointed_part == 1) {
        int32_t arrow_width = self->arrow_width;
        frame->top = 0;
        frame->left = arrow_width;
        frame->bottom = arrow_width;
        frame->picture = 10;
        frame->right = arrow_width * 2;
        int32_t picture = Layout_Load(pictures, pictures->list.ref.obj, &frame->picture);
        Layout_Touch(pictures, picture);
        frame->knob = target->vtbl;
        VCALL(target, 0x4c, Layout_Image(pictures, picture), position / 1000, position % 1000, &frame->left, 0, 0);
    }

    pictures = (Layout *)self->pictures;
    int32_t arrow_width = self->arrow_width;
    frame->position = ((AssetList *)pictures)->entries[10].priority;
    int32_t knob_width = self->knob_width;
    frame->bottom = arrow_width;
    int32_t drag_mode = self->drag_mode;
    frame->left = arrow_width * 2;
    frame->top = 0;
    frame->right = arrow_width * 2 + knob_width;
    if (drag_mode == 3) {
        frame->knob = self->drag_position;
    } else {
        int32_t range = self->maximum - self->minimum;
        frame->knob = ((self->value - self->minimum) * (self->track_width - knob_width) + range / 2) / range;
    }

    void *loader = pictures->list.ref.obj;
    frame->picture = 10;
    int32_t picture = Layout_Load(pictures, loader, &frame->picture);
    position = frame->position;
    Layout_Touch(pictures, picture);
    VCALL(target, 0x4c, Layout_Image(pictures, picture), position / 1000 + self->arrow_width + frame->knob,
          position % 1000, &frame->left, 0, 0);
    return 0;
}
