#include "../types/tutorial.h"

/* Processes the queue entries, clears their slots, then handles the selected entry. */
GAME_FN(0x48e0b0, THISCALL, uint32_t, TutorialMenu_DrawItems, (TutorialMenu *self, void *renderer)) {
    uint8_t *frame = (uint8_t *)guest_frame();

    if (self->item_count > 0) {
        *(uint32_t *)(frame + 0x14) = 8u;
        uint32_t count = 0u;
        do {
            uint8_t *names = (uint8_t *)self->pictures.list.names;
            uint32_t offset = *(uint32_t *)(frame + 0x14);
            count += 1u;
            int32_t value = *(int32_t *)(names + offset + 4u);
            void *shared = self->pictures.list.ref.obj;
            *(uint32_t *)(frame + 0x1c) = count;
            *(uint32_t *)(frame + 0x10) = count;

            uint32_t *shared_vtbl = *(uint32_t **)shared;
            CALL_THIS(shared_vtbl[0], shared, frame + 0x10);

            uint32_t item = *(uint32_t *)(frame + 0x10);
            Layout *pictures = &self->pictures;
            uint32_t *pictures_vtbl = *(uint32_t **)pictures;
            CALL_THIS(pictures_vtbl[2], pictures, item, -1);

            uint32_t *shown = FIELD(uint32_t *, self, 0x44);
            uint32_t shown_index = *(uint32_t *)(frame + 0x10);
            shown[shown_index] = 0u;

            int32_t high = value / 1000;
            int32_t low = value % 1000;
            uint32_t *renderer_vtbl = *(uint32_t **)renderer;
            *(uint32_t *)(frame + 0x18) = (uint32_t)renderer_vtbl;

            OwnedPtr *images = (OwnedPtr *)self->pictures.list.images.first;
            uint32_t image_index = *(uint32_t *)(frame + 0x10);
            uint32_t image = (uint32_t)images[image_index].ptr;
            CALL_THIS(renderer_vtbl[3], renderer, image, high, low, 0u, 0u, 0u);

            offset += 8u;
            *(uint32_t *)(frame + 0x14) = offset;
            count = *(uint32_t *)(frame + 0x1c);
        } while ((int32_t)count < self->item_count);
    }

    int32_t selected = self->selected;
    if (selected >= 0) {
        int32_t count = self->item_count;
        if (selected <= count) {
            uint32_t slot = (uint32_t)selected + (uint32_t)count + 1u;
            uint8_t *names = (uint8_t *)self->pictures.list.names;
            *(uint32_t *)(frame + 0x24) = slot;
            int32_t value = *(int32_t *)(names + slot * 8u + 4u);

            void *shared = self->pictures.list.ref.obj;
            uint32_t *shared_vtbl = *(uint32_t **)shared;
            CALL_THIS(shared_vtbl[0], shared, frame + 0x24);

            uint32_t item = *(uint32_t *)(frame + 0x24);
            Layout *pictures = &self->pictures;
            uint32_t *pictures_vtbl = *(uint32_t **)pictures;
            CALL_THIS(pictures_vtbl[2], pictures, item, -1);

            uint32_t *shown = FIELD(uint32_t *, self, 0x44);
            uint32_t shown_index = *(uint32_t *)(frame + 0x24);
            shown[shown_index] = 0u;

            int32_t high = value / 1000;
            int32_t low = value % 1000;
            uint32_t *renderer_vtbl = *(uint32_t **)renderer;

            OwnedPtr *images = (OwnedPtr *)self->pictures.list.images.first;
            uint32_t image_index = *(uint32_t *)(frame + 0x24);
            uint32_t image = (uint32_t)images[image_index].ptr;
            return CALL_THIS(renderer_vtbl[3], renderer, image, high, low, 0u, 0u, 0u);
        }
    }

    return (uint32_t)selected;
}
