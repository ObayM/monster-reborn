#include "../types/dialogs.h"

/* Draws the six attribute icons, dimmed when unavailable, then the name of the current one. */
GAME_FN(0x442df0, THISCALL, uint32_t, AttributeDialog_Draw, (AttributeDialog *self, uint8_t *arg))
{
    uint8_t *frame = (uint8_t *)guest_frame();
    uint8_t *icon_owner;
    uint8_t *vtbl;
    uint8_t *embedded;
    uint8_t *icon_slots;
    uint8_t *icon_images;
    uint8_t *image;
    uint8_t *names;
    uint8_t *renderer;
    uint8_t *renderer_vtbl;
    uint8_t *name_style_vtbl;
    uint8_t *slot_pos;
    uint32_t index;
    uint32_t i;
    uint32_t step;
    uint32_t mask;
    uint32_t x;
    uint32_t y;
    uint32_t text_obj;
    int32_t width;
    int32_t columns;
    int32_t current;

    CALL(Dialog_Draw, self, arg);
    if (self->dialog.popup.fade != 0)
        return (uint32_t)self->dialog.popup.fade;

    icon_owner = (uint8_t *)self->icons.list.ref.obj;
    embedded = (uint8_t *)&self->icons;
    FIELD(uint32_t, frame, 0x14) = 0;
    vtbl = (uint8_t *)(uintptr_t)FIELD(uint32_t, icon_owner, 0);
    CALL_THIS(FIELD(uint32_t, vtbl, 0), icon_owner, frame + 0x14);

    index = FIELD(uint32_t, frame, 0x14);
    vtbl = (uint8_t *)(uintptr_t)FIELD(uint32_t, embedded, 0);
    CALL_THIS(FIELD(uint32_t, vtbl, 8), embedded, index, 0xffffffffu);

    icon_slots = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x110);
    index = FIELD(uint32_t, frame, 0x14);
    FIELD(uint32_t, icon_slots, index * 4u) = 0;

    icon_images = self->icons.list.images.first;
    index = FIELD(uint32_t, frame, 0x14);
    image = (uint8_t *)(uintptr_t)FIELD(uint32_t, icon_images, index * 8u + 4u);
    vtbl = (uint8_t *)(uintptr_t)FIELD(uint32_t, image, 0);
    CALL_THIS(FIELD(uint32_t, vtbl, 0x38), image, frame + 0x10, frame + 0x1c);

    width = FIELD(int32_t, frame, 0x10);
    names = (uint8_t *)(uintptr_t)self->icons.list.names;
    columns = FIELD(int32_t, names, 4);
    step = (uint32_t)(width / columns);
    FIELD(uint32_t, frame, 0x10) = step;

    for (i = 0; i < 6u; i++) {
        slot_pos = (uint8_t *)(uintptr_t)CALL(AttributeDialog_GetSlotPos, self, frame + 0x30, i);

        x = FIELD(uint32_t, slot_pos, 0);
        y = FIELD(uint32_t, slot_pos, 4);
        FIELD(uint32_t, frame, 0x20) = x;
        FIELD(uint32_t, frame, 0x24) = y;
        step = FIELD(uint32_t, frame, 0x10);
        FIELD(uint32_t, frame, 0x38) = i * step;
        FIELD(uint32_t, frame, 0x44) = FIELD(uint32_t, frame, 0x1c);
        FIELD(uint32_t, frame, 0x28) = step + step;
        x = FIELD(uint32_t, frame, 0x1c);
        FIELD(uint32_t, frame, 0x2c) = x + x;
        FIELD(uint32_t, frame, 0x3c) = 0;
        FIELD(uint32_t, frame, 0x40) = (i + 1u) * step;
        FIELD(uint32_t, frame, 0x18) = 0x100u;

        mask = 1u << (i & 31u);
        if ((((uint32_t)self->dialog.popup.answer & mask) == 0) ||
            ((FIELD(uint8_t, self, 0x190) & 2u) != 0)) {
            if ((self->allowed & mask) == 0)
                FIELD(uint32_t, frame, 0x18) = 0x20u;
            else if (i != (uint32_t)self->current)
                FIELD(uint32_t, frame, 0x18) = 0x80u;
        }

        icon_owner = (uint8_t *)self->icons.list.ref.obj;
        FIELD(uint32_t, frame, 0x14) = 0;
        vtbl = (uint8_t *)(uintptr_t)FIELD(uint32_t, icon_owner, 0);
        CALL_THIS(FIELD(uint32_t, vtbl, 0), icon_owner, frame + 0x14);

        index = FIELD(uint32_t, frame, 0x14);
        vtbl = (uint8_t *)(uintptr_t)FIELD(uint32_t, embedded, 0);
        CALL_THIS(FIELD(uint32_t, vtbl, 8), embedded, index, 0xffffffffu);

        icon_slots = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x110);
        index = FIELD(uint32_t, frame, 0x14);
        FIELD(uint32_t, icon_slots, index * 4u) = 0;

        icon_images = self->icons.list.images.first;
        index = FIELD(uint32_t, frame, 0x14);
        image = (uint8_t *)(uintptr_t)FIELD(uint32_t, icon_images, index * 8u + 4u);
        renderer = (uint8_t *)(uintptr_t)FIELD(uint32_t, frame, 0x4c);
        vtbl = (uint8_t *)(uintptr_t)FIELD(uint32_t, renderer, 0);
        CALL_THIS(FIELD(uint32_t, vtbl, 0x48), renderer,
                  image,
                  FIELD(uint32_t, frame, 0x20),
                  FIELD(uint32_t, frame, 0x24),
                  FIELD(uint32_t, frame, 0x18),
                  frame + 0x38,
                  frame + 0x28,
                  0);
    }

    current = self->current;
    if (current < 0)
        return (uint32_t)current;

    embedded = (uint8_t *)self->name_style;
    vtbl = (uint8_t *)(uintptr_t)FIELD(uint32_t, embedded, 0);
    image = (uint8_t *)(uintptr_t)CALL_THIS(FIELD(uint32_t, vtbl, 8), embedded);

    vtbl = (uint8_t *)(uintptr_t)FIELD(uint32_t, image, 0);
    CALL_THIS(FIELD(uint32_t, vtbl, 0x38), image, frame + 0x10, frame + 0x1c);

    width = FIELD(int32_t, frame, 0x10);
    x = (uint32_t)self->dialog.popup.y + 0x18u;
    y = (uint32_t)self->dialog.popup.x - (uint32_t)(width / 2);

    renderer = (uint8_t *)(uintptr_t)FIELD(uint32_t, frame, 0x4c);
    renderer_vtbl = (uint8_t *)(uintptr_t)FIELD(uint32_t, renderer, 0);
    name_style_vtbl = (uint8_t *)(uintptr_t)FIELD(uint32_t, embedded, 0);
    text_obj = CALL_THIS(FIELD(uint32_t, name_style_vtbl, 8), embedded);
    return CALL_THIS(FIELD(uint32_t, renderer_vtbl, 0x4c), renderer, text_obj, y, x, 0, 0, 0);
}
