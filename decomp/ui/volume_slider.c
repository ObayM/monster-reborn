/* The volume sliders of the options */
#include "../types/asset_list.h"
#include "../pictures.h"
#include "../types/popup.h"
#include "../types/screen.h"

/* constructor: initialises fields, calls base-style init with the mouse and sets the final vtable */
GAME_FN(0x484840, THISCALL, uint32_t, VolumeSlider_Construct, (VolumeSlider *self)) {
    self->game.obj = NULL;
    self->game.vtbl = ADDR(MouseRef_Vtable);
    self->game.prev = NULL;
    self->game.next = NULL;
    self->y = 0;
    self->x = 0;
    self->origin_y = 0;
    self->origin_x = 0;
    self->drag_mode = -1;
    self->unknown_34 = -1;
    self->vtbl = ADDR(ScrollBar_Vtable);
    self->reported_part = 0;
    self->shown = 0;
    self->height = 16;
    self->arrow_width = 16;
    self->knob_width = 16;
    self->track_width = 0x80;
    self->vertical = 0;
    self->minimum = 0;
    self->maximum = 0x70;
    self->value = 0;
    uint32_t mouse = CALL(Mouse_Get);
    CALL(Control_SetMouse, self, ADDR(MouseRef_Vtable), mouse, 0, 0);
    self->vtbl = ADDR(VolumeSlider_Vtable);
    return (uint32_t)self;
}

/* resets the vtables and detaches the shared mouse reference, deleting the mouse if this was its last owner */
GAME_FN(0x484900, THISCALL, void, VolumeSlider_Destruct, (Control *self)) {
    SharedRef *ref = &self->game;

    self->vtbl = ADDR(Control_Vtable);
    ref->vtbl = ADDR(MouseRef_Vtable);

    if (ref->next != NULL) {
        if (ref->next == ref) {
            void *obj = ref->obj;
            if (obj != NULL) {
                uint32_t vtbl = *(uint32_t *)obj;
                CALL_THIS(((uint32_t *)vtbl)[0x24 / 4], obj, 1);
            }
        } else {
            ref->next->prev = ref->prev;
            ref->prev->next = ref->next;
        }
        ref->prev = NULL;
        ref->next = NULL;
    }

    ref->obj = NULL;
    ref->vtbl = ADDR(BaseRef_Vtable);
}

GAME_DELETE(0x485000, VolumeSlider_Delete, VolumeSlider_Destruct)

/* Sets up the volume slider's ranges from a source object's time values (ms split into sec/ms), then calls two virtual methods */
GAME_FN(0x48bc20, THISCALL, uint32_t, VolumeSlider_Init, (VolumeSlider *self, uint8_t *src)) {
    self->pictures = (uint32_t)src;
    uint8_t *media = FIELD(uint8_t *, src, 0x8);
    int32_t total_ms = FIELD(int32_t, media, 0x64);
    int32_t end_ms = FIELD(int32_t, media, 0x5c);
    int32_t start_ms = FIELD(int32_t, media, 0x54);
    self->minimum = 0;
    int32_t seconds = total_ms / 1000;
    self->maximum = 15;
    self->height = seconds;
    self->arrow_width = seconds;
    self->knob_width = total_ms % 1000;
    self->track_width = end_ms / 1000 - start_ms / 1000 - seconds;
    self->page_step = 1;
    self->vertical = 1;
    self->unknown_34 = -1;
    if (self->shown != 1) {
        self->shown = 1;
        self->unknown_34 = -1;
    }
    media = FIELD(uint8_t *, src, 0x8);
    start_ms = FIELD(int32_t, media, 0x54);
    uint32_t *vtable = FIELD(uint32_t *, self, 0);
    CALL_THIS(vtable[1], self, (uint32_t)(start_ms / 1000), (uint32_t)(start_ms % 1000));
    vtable = FIELD(uint32_t *, self, 0);
    return CALL_THIS(vtable[3], self, 0, 0);
}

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
