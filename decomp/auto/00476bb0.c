#include "../pictures.h"
#include "../types/side_balance.h"

/* handles a UI event: kind 0 redraws a status panel, kind 1 updates a list entry */
GAME_FN(0x476bb0, THISCALL, uint32_t, SideBalance_SetPanel, (SideBalance *self, uint32_t kind, uint32_t entry)) {
    if (kind == 0) {
        Surface *panel = &self->panels[self->front];
        Surface *picture = (Surface *)CALL(ImageList_Get, &self->pictures.list, entry);
        CALL(Surface_BlitConvert, panel, picture, 0u, 0u, 0u, 0u, 0u);
        if (entry == 2) {
            self->mark0_x = 0x35;
            self->mark0_y = 0x28;
            self->numbers[0].unknown_ac = 1;
            return 0;
        }
        if (entry == 3) {
            self->numbers[0].unknown_ac = 0;
            return 0;
        }
        if (entry == 4) {
            self->mark0_x = 0x35;
            self->mark0_y = 0x97;
            self->numbers[0].unknown_ac = 1;
            return 0;
        }
        return entry - 4;
    }

    if (kind == 1) {
        uint32_t slot = entry;
        void *ref_object = self->pictures.list.ref.obj;
        uint32_t ref_vtable = *(uint32_t *)ref_object;
        CALL_THIS(*(uint32_t *)ref_vtable, ref_object, &slot);
        uint32_t index = slot;
        uint32_t list_vtable = *(uint32_t *)&self->pictures.list;
        CALL_THIS(*(uint32_t *)(list_vtable + SCREEN_OBJECT_UPDATE), &self->pictures.list, index, 0xffffffffu);
        uint32_t *ages = (uint32_t *)FIELD(uint32_t, &self->pictures.list, 0x28);
        ages[slot] = 0;
        OwnedPtr *pictures = (OwnedPtr *)self->pictures.list.images.first;
        Surface *picture = pictures[slot].ptr;
        Surface *panel = &self->panels[self->back];
        CALL(Surface_BlitConvert, panel, picture, 0u, 0u, 0u, 0u, 0u);
        if (entry == 5) {
            self->mark1_x = 0x37;
            self->mark1_y = 0x2d;
            self->numbers[1].unknown_ac = 1;
            return 0;
        }
        if (entry == 6) {
            self->numbers[1].unknown_ac = 0;
            return 0;
        }
        if (entry == 7) {
            self->mark1_x = 0x37;
            self->mark1_y = 0x93;
            self->numbers[1].unknown_ac = 1;
            return 0;
        }
        return entry - 7;
    }

    return kind - 1;
}
