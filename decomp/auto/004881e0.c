#include "../types/asset_list.h"
#include "../pictures.h"
#include "../types/popup.h"
#include "../types/surface.h"

/* the slots of the original frame the calls below write into */
typedef struct HitFrame {
    uint8_t unused[0x10];
    int32_t slot;
    int32_t mouse_y;
    int32_t split;
    int32_t mouse_x;
    int32_t width;
    int32_t height;
} HitFrame;

/* whether the pointer is on an opaque pixel of the upper or lower half's picture */
GAME_FN(0x4881e0, THISCALL, int32_t, Dialog_HitTest, (Dialog *self)) {
    HitFrame *frame = (HitFrame *)(uintptr_t)guest_frame();
    Layout *pictures = &self->pictures;

    VCALL(Mouse_Object, 4, &frame->mouse_x, &frame->mouse_y);

    int32_t height = self->popup.height;
    int32_t top = self->popup.y - height / 2;
    frame->slot = 0;
    frame->split = height + top;
    uint32_t image = picture(pictures, &frame->slot);
    VCALL(image, SURFACE_GET_SIZE, &frame->width, &frame->height);
    int32_t left = self->popup.x - frame->width / 2;

    if (frame->mouse_y < frame->split) {
        AssetEntry *entries = (AssetEntry *)pictures->list.names;
        frame->slot = 0;
        int32_t position = entries[0].priority;
        image = picture(pictures, &frame->slot);
        int32_t y = position % 1000 - top + frame->mouse_y;
        int32_t x = frame->mouse_x - left;
        return VCALL(image, SURFACE_GET_PIXEL_OPACITY, x, y) != 0;
    }

    /* picture() written out: here the original reads the slot mapper before it writes the slot */
    AssetEntry *entries = (AssetEntry *)pictures->list.names;
    void *mapper = pictures->list.ref.obj;
    frame->slot = 1;
    int32_t position = entries[1].priority;
    VCALL(mapper, 0, &frame->slot);
    VCALL(pictures, 8, frame->slot, 0xffffffff);
    FIELD(uint32_t *, pictures, 0x28)[frame->slot] = 0;
    image = (uint32_t)((OwnedPtr *)pictures->list.images.first)[frame->slot].ptr;
    int32_t y = position - frame->split + frame->mouse_y;
    int32_t x = frame->mouse_x - left;
    return VCALL(image, SURFACE_GET_PIXEL_OPACITY, x, y) != 0;
}
