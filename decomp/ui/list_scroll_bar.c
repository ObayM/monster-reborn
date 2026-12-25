/* Scroll bar of the file window */
#include "../types/asset_list.h"
#include "../types/duel_list.h"
#include "../pictures.h"
#include "../types/surface.h"
#include "../types/thin_scroll_bar.h"

/* the locals, as the original lays them out from S+0x10 */
typedef struct LoadFrame {
    uint8_t unknown_00[2];
    uint8_t text_alloc;         /* 0x02 */
    uint8_t prefix_alloc;       /* 0x03 */
    uint32_t number;            /* 0x04  the picture */
    int32_t knob_height;        /* 0x08 */
    int32_t arrow_height;       /* 0x0c */
    int32_t width;              /* 0x10 */
    int32_t knob_width;         /* 0x14 */
    String prefix;              /* 0x18 */
    String text;                /* 0x28 */
    uint8_t unknown_38[8];
} LoadFrame;

/* loads the bar's pictures from "Mege/y/" plus the name, takes its sizes from the arrow and knob pictures and
 * releases the name */
GAME_FN(0x473000, THISCALL, void, ListScrollBar_Load,
    (ThinScrollBar *self, uint32_t name_alloc, char *name, uint32_t name_length, uint32_t name_room)) {
    LoadFrame frame;
    uint32_t joined[4];
    Layout *pictures = &self->pictures;
    uint32_t source = name ? (uint32_t)name : ADDR(String_Empty);

    uint32_t text = CALL(String_Construct, &frame.text, source, &frame.text_alloc);
    uint32_t prefix = CALL(String_Construct, &frame.prefix, STR(0x5eb5e0, "Mege/y/"), &frame.prefix_alloc);
    CALL(String_Concat, joined, prefix, text);
    VCALL(pictures, ASSETLIST_LOAD_FROM_FILE, joined[0], joined[1], joined[2], joined[3]);
    CALL(String_Tidy, &frame.prefix, 1);
    CALL(String_Tidy, &frame.text, 1);

    /* picture 0 is the arrow, 2 the knob */
    frame.number = 0;
    VCALL(pictures->list.ref.obj, 0, &frame.number);
    VCALL(pictures, ASSETLIST_USE, frame.number, 0xffffffff);
    FIELD(uint32_t *, pictures, 0x28)[frame.number] = 0;
    void *arrow = ((OwnedPtr *)pictures->list.images.first)[frame.number].ptr;
    VCALL(arrow, SURFACE_GET_SIZE, &frame.width, &frame.arrow_height);

    frame.number = 2;
    VCALL(pictures->list.ref.obj, 0, &frame.number);
    VCALL(pictures, ASSETLIST_USE, frame.number, 0xffffffff);
    FIELD(uint32_t *, pictures, 0x28)[frame.number] = 0;
    void *knob = ((OwnedPtr *)pictures->list.images.first)[frame.number].ptr;
    VCALL(knob, SURFACE_GET_SIZE, &frame.knob_width, &frame.knob_height);

    self->width = frame.knob_height;
    self->arrow_height = frame.knob_height;
    self->thumb_height = frame.arrow_height;
    self->track_height = 0x4f;
    self->page = 6;
    self->unknown_50 = 0;
    VCALL(self, CONTROL_SET_POSITION, 0, 0);

    if (name) {
        uint8_t users = FIELD(uint8_t, name, -1);
        if (users == 0 || users == 0xff)
            CALL(Mem_Free, name - 1);
        else
            FIELD(uint8_t, name, -1) = (uint8_t)(users - 1);
    }
}

/* forwards to ScrollBar_Update on the incoming this pointer, discarding its result and returning 0 */
GAME_FN(0x4731a0, THISCALL, uint32_t, ListScrollBar_Update, (void *self)) {
    CALL(ScrollBar_Update, self);
    return 0;
}

/* asks the shared object of the pictures for a free picture index, marks the layout slot taken and returns the index */
static uint32_t ListScrollBar_TakeIndex(ScrollBar *self, uint32_t index) {
    Layout *pictures = &self->pictures;
    void *shared = (void *)pictures->list.ref.obj;
    VCALL(shared, 0, &index);
    VCALL(pictures, 8, index, 0xffffffff);
    FIELD(uint32_t, FIELD(uint32_t, pictures, 0x28), index * 4) = 0;
    return index;
}

/* draws the scroll bar by sending one message per part to the target window */
GAME_FN(0x4731b0, THISCALL, uint32_t, ListScrollBar_Draw, (ScrollBar *self, void *target)) {
    Layout *pictures = &self->pictures;
    if (!self->shown) return 0;

    if (self->reported_part == -1) {
        uint32_t index = ListScrollBar_TakeIndex(self, 2);
        void *picture = ((OwnedPtr *)pictures->list.images.first)[index].ptr;
        VCALL(target, 8, picture, 0x115, 0x49, 0, 0, 0);
    } else if (self->reported_part == 1) {
        uint32_t index = ListScrollBar_TakeIndex(self, 3);
        void *picture = ((OwnedPtr *)pictures->list.images.first)[index].ptr;
        VCALL(target, 8, picture, 0x115, self->track_width + self->arrow_width + 0x49, 0, 0, 0);
    }

    int32_t position;
    if (self->drag_mode == 3) {
        position = self->drag_position;
    } else {
        int32_t track = self->track_width - self->knob_width;
        int32_t range = self->maximum - self->minimum;
        position = (range / 2 + track * (self->value - self->minimum)) / range;
    }

    uint32_t index = ListScrollBar_TakeIndex(self, 0);
    void *picture = ((OwnedPtr *)pictures->list.images.first)[index].ptr;
    VCALL(target, 8, picture, 0x115, self->arrow_width + position + 0x49, 0, 0, 0);
    return 0;
}
