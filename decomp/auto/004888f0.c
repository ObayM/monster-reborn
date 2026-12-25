#include "../types/asset_list.h"
#include "../types/pointer_glide.h"
#include "../types/screen.h"

/* loads the picture *index names and reads its size */
static void Title_PictureSize(TitleScreen *self, int32_t *index, int32_t *width, int32_t *height) {
    Layout *layout = &self->pictures;
    void *loader = layout->list.ref.obj;
    VCALL(loader, 0, index);
    VCALL(layout, ASSETLIST_USE, *index, -1);
    ((int32_t *)((AssetList *)layout)->age.data)[*index] = 0;
    VCALL(((OwnedPtr *)layout->list.images.first)[*index].ptr, SURFACE_GET_SIZE, width, height);
}

/* The sub menu item under the pointer: 0 to 4 and 5 to 9 are rows of a list, 10 and 11 two buttons. -1, -2 and -3
 * mean none. A change of item restarts the counter */
GAME_FN(0x4888f0, THISCALL, int32_t, TitleScreen_HitTestSubMenu, (TitleScreen *self)) {
    /* on the original's stack */
    struct {
        int32_t item;
        int32_t index;
        int32_t x, y;    /* of the pointer */
        int32_t size[3]; /* the size of the picture, and the name offset of the button */
    } *frame = (void *)(uintptr_t)(guest_frame() + 0xc);

    PointerGlide *glide = (PointerGlide *)Pointer_Object;
    if (glide->moving) {
        /* where it is being moved to */
        frame->x = glide->from_x + glide->dx;
        frame->y = glide->from_y + glide->dy;
    } else {
        VCALL(Mouse_Object, 4, &frame->x, &frame->y);
    }

    int32_t state = self->state;
    if (state == 2) {
        int32_t position = ((AssetList *)&self->pictures)->entries[8].priority;
        frame->index = 8;
        frame->item = -1;
        Title_PictureSize(self, &frame->index, &frame->size[0], &frame->size[1]);

        int32_t x = frame->x;
        int32_t y = frame->y;
        int32_t width = frame->size[0];
        int32_t height = frame->size[1];
        int32_t left = position / 1000;
        if (left <= x && x < left + width) {
            int32_t top = position % 1000;
            if (top <= y && y < top + height)
                frame->item = (y - top) * 5 / height;
        }
    } else if (state == 3) {
        int32_t position = ((AssetList *)&self->pictures)->entries[15].priority;
        frame->index = 15;
        frame->item = -2;
        Title_PictureSize(self, &frame->index, &frame->size[1], &frame->size[0]);

        int32_t x = frame->x;
        int32_t y = frame->y;
        int32_t width = frame->size[1];
        int32_t height = frame->size[0];
        int32_t left = position / 1000;
        if (left <= x && x < left + width) {
            int32_t top = position % 1000;
            if (top <= y && y < top + height)
                frame->item = (y - top) * 5 / height + 5;
        }
    } else if (state == 4) {
        frame->item = -3;
        frame->size[0] = 0x110;
        for (int32_t button = 10; button < 12; button++) {
            uint8_t *names = (uint8_t *)((AssetList *)&self->pictures)->entries;
            int32_t position = FIELD(int32_t, names + frame->size[0], 0xc) + FIELD(int32_t, names, 0x114);
            frame->index = button + 25;
            Title_PictureSize(self, &frame->index, &frame->size[1], &frame->size[2]);

            int32_t x = frame->x;
            int32_t y = frame->y;
            int32_t width = frame->size[1];
            int32_t height = frame->size[2];
            int32_t left = position / 1000;
            if (left <= x && x < left + width) {
                int32_t top = position % 1000;
                if (top <= y && y < top + height)
                    frame->item = button;
            }

            frame->size[0] += 8;
        }
    }

    int32_t item = frame->item;
    if (self->choice != item) {
        self->choice = item;
        self->unknown_1c = 0;
    }
    return item;
}
