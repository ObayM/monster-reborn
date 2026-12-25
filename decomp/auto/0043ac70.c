#include "../types/duel_list.h"

/* hit-tests the mouse against the card shown in the slot the scroll bar points at */
GAME_FN(0x43ac70, THISCALL, uint32_t, DuelList_HitTest, (DuelList *self)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t *mouse_x = (uint32_t *)(frame + 0x18);   /* local E-4, [esp+0x18] */
    uint32_t *mouse_y = (uint32_t *)(frame + 0x14);   /* local E-8, [esp+0x14] */
    uint32_t *slot = (uint32_t *)(frame + 0x10);      /* local E-0xc, [esp+0x10] */

    VCALL(Mouse_Object, 4, mouse_x, mouse_y);

    int32_t left = self->popup.x - self->popup.width / 2;
    int32_t top = self->popup.y - self->popup.height / 2;

    *slot = self->scroll.shown;

    void *mapper = self->pictures.list.ref.obj;
    VCALL(mapper, 0, slot);

    uint32_t index = *slot;
    VCALL(&self->pictures, 8, index, 0xffffffffu);

    index = *slot;
    uint32_t *counts = (uint32_t *)FIELD(uint32_t, &self->pictures, 0x28);
    counts[index] = 0;

    OwnedPtr *images = (OwnedPtr *)self->pictures.list.images.first;
    index = *slot;
    void *card = images[index].ptr;

    uint32_t hit = VCALL(card, 0x6c, (uint32_t)(*mouse_x - left), (uint32_t)(*mouse_y - top));
    if (hit != 0)
        return (hit & 0xffffff00u) | 1u;

    if (self->kind != LIST_FUSION)
        return 0;

    VCALL(&self->scroll, 0x30);
    return self->scroll.pointed_part == 3;
}
