#include "../types/asset_list.h"
#include "../types/tutorial.h"

/* has the picture *index names loaded and notes that it was just used */
static inline void Layout_Load(Layout *layout, void *loader, int32_t *index) {
    VCALL(loader, 0, index);
    VCALL(layout, ASSETLIST_USE, *index, -1);
    ((int32_t *)((AssetList *)layout)->age.data)[*index] = 0;
}

static inline Surface *Layout_Image(Layout *layout, int32_t index) {
    return ((OwnedPtr *)layout->list.images.first)[index].ptr;
}

/* Draws the entries of the menu (pictures 1 on) and over them the lit picture of the selected one. The layout's
 * names give the positions as x * 1000 + y */
GAME_FN(0x48e0b0, THISCALL, uint32_t, TutorialMenu_DrawItems, (TutorialMenu *self, Surface *target)) {
    /* on the original's stack */
    struct {
        int32_t index;
        int32_t name_offset;
        uint32_t target_vtbl;
        int32_t entry;
        int32_t unused;
        int32_t lit;
    } *frame = (void *)(uintptr_t)(guest_frame() + 0x10);

    if (self->item_count > 0) {
        frame->name_offset = 8;
        int32_t entry = 0;
        do {
            uint8_t *names = (uint8_t *)((AssetList *)&self->pictures)->entries;
            int32_t offset = frame->name_offset;
            entry++;
            int32_t position = FIELD(int32_t, names + offset, 4); /* names[entry].priority */
            void *loader = self->pictures.list.ref.obj;
            frame->entry = entry;
            frame->index = entry;
            Layout_Load(&self->pictures, loader, &frame->index);

            uint32_t vtbl = target->vtbl;
            frame->target_vtbl = vtbl;
            CALL_THIS(FIELD(uint32_t, vtbl, SURFACE_DRAW), target, Layout_Image(&self->pictures, frame->index),
                      position / 1000, position % 1000, 0, 0, 0);
            frame->name_offset = offset + 8;
            entry = frame->entry;
        } while (entry < self->item_count);
    }

    int32_t selected = self->selected;
    if (selected >= 0) {
        int32_t item_count = self->item_count;
        if (selected <= item_count) {
            int32_t lit = selected + item_count + 1;
            AssetEntry *names = ((AssetList *)&self->pictures)->entries;
            frame->lit = lit;
            int32_t position = names[lit].priority;
            Layout_Load(&self->pictures, self->pictures.list.ref.obj, &frame->lit);
            return VCALL(target, SURFACE_DRAW, Layout_Image(&self->pictures, frame->lit), position / 1000,
                         position % 1000, 0, 0, 0);
        }
    }
    return selected;
}
