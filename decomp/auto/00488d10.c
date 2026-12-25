#include "../types/asset_list.h"
#include "../pictures.h"
#include "../types/screen.h"

/* Has the mouse pointer glide to an item of a menu, if the keys are in use. state is the menu's TitleScreen.state */
GAME_FN(0x488d10, THISCALL, uint32_t, TitleScreen_MoveCursorToItem, (TitleScreen *self, int32_t state, int32_t item)) {
    /* on the original's stack, the calls below write picture sizes over the arguments kept here */
    struct {
        int32_t self;
        int32_t unused;
        int32_t state;
        int32_t item;
    } *frame = (void *)(uintptr_t)(guest_frame() + 8);
    uint32_t pointer = Pointer_Object;

    frame->self = (int32_t)(uintptr_t)self;
    frame->state = state;
    frame->item = item;
    int32_t page = frame->state;

    if (page == 2 || page == 3) {
        AssetEntry *names = ((AssetList *)&self->pictures)->entries;
        int32_t list = page == 2 ? 8 : 15; /* the picture of the five rows */
        int32_t position = names[list].priority;
        Surface *picture = (Surface *)CALL(ImageList_Get, &self->pictures, list);
        VCALL(picture, SURFACE_GET_SIZE, &frame->self, &frame->state);
        int32_t row_height = frame->state / 5;
        frame->state = row_height;
        uint32_t below = ((uint32_t)frame->item + 1) * (uint32_t)row_height;
        int32_t y = position % 1000;
        return CALL(PointerGlide_StartIfKeysUsed, pointer, y, 400, below + y - 1);
    }

    if (page == 8) {
        AssetEntry *names = ((AssetList *)&self->options)->entries;
        int32_t choice = frame->item;
        if (choice >= 2) {
            int32_t index = choice - 1;
            int32_t position = names[index].priority;
            Surface *picture = (Surface *)CALL(ImageList_Get, &self->options, index);
            VCALL(picture, SURFACE_GET_SIZE, &frame->item, &frame->state);
            int32_t width = frame->item;
            int32_t height = frame->state;
            return CALL(PointerGlide_StartIfKeysUsed, pointer, height >> 31, position / 1000 + width / 2,
                        position % 1000 + height / 2);
        }
        int32_t base = TitleScreen_MenuBaseIndex;
        int32_t size = names[base + 2].priority;
        int32_t position = names[choice + base].priority;
        return CALL(PointerGlide_StartIfKeysUsed, pointer, position % 1000, position / 1000 + size / 1000 / 2,
                    size % 1000 / 2 + position % 1000);
    }

    if (page == 4) {
        int32_t button = frame->item;
        if (button < 0)
            return button;

        AssetEntry *names = ((AssetList *)&self->pictures)->entries;
        int32_t index = button + 0x23;
        frame->item = index;
        int32_t position = names[index].priority + names[34].priority;

        void *loader = self->pictures.list.ref.obj;
        VCALL(loader, 0, &frame->item);
        VCALL(&self->pictures, ASSETLIST_USE, frame->item, -1);
        ((int32_t *)((AssetList *)&self->pictures)->age.data)[frame->item] = 0;
        Surface *picture = ((OwnedPtr *)self->pictures.list.images.first)[frame->item].ptr;
        VCALL(picture, SURFACE_GET_SIZE, &frame->state, &frame->self);

        int32_t width = frame->state;
        int32_t height = frame->self;
        return CALL(PointerGlide_StartIfKeysUsed, pointer, height >> 31, position / 1000 + width / 2,
                    position % 1000 + height / 2);
    }

    return page;
}
