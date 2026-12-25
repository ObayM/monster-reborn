#include "../types/dialogs.h"
#include "../types/keys.h"

/* highlights the type cell under the pointer and answers with it once the cell is clicked or KEY_CONFIRM is pressed */
GAME_FN(0x4420d0, THISCALL, uint32_t, TypeDialog_HandleInput, (TypeDialog *self, void *input))
{
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t result;
    uint32_t *vtable;
    uint8_t *object;
    int32_t type;

    vtable = *(uint32_t **)input;
    CALL_THIS(vtable[1], input,
              (uint32_t)(uintptr_t)(frame + 0x14),
              (uint32_t)(uintptr_t)(frame + 0x18));

    result = self->selected;
    self->shown = result;
    self->selected = -1;

    vtable = *(uint32_t **)self;
    result = CALL_THIS(vtable[6], self);
    if ((result & 0xffu) == 0)
        return result;

    /* the shared object the type icons are held through, inside self->icons */
    object = *(uint8_t **)((uint8_t *)self + 0x138);
    *(volatile uint32_t *)(frame + 0x2c) = 1u;
    vtable = *(uint32_t **)object;
    CALL_THIS(vtable[0], object, (uint32_t)(uintptr_t)(frame + 0x2c));

    {
        uint32_t index = *(volatile uint32_t *)(frame + 0x2c);
        vtable = *(uint32_t **)((uint8_t *)self + 0xe8);
        CALL_THIS(vtable[2], (uint8_t *)self + 0xe8, index, 0xffffffffu);

        index = *(volatile uint32_t *)(frame + 0x2c);
        *(volatile uint32_t *)(FIELD(uint8_t *, self, 0x110) + index * 4u) = 0;

        index = *(volatile uint32_t *)(frame + 0x2c);
        object = ((OwnedPtr *)self->icons.list.images.first)[index].ptr;
        vtable = *(uint32_t **)object;
        CALL_THIS(vtable[14], object,
                  (uint32_t)(uintptr_t)(frame + 0x10),
                  (uint32_t)(uintptr_t)(frame + 0x1c));
    }

    {
        int32_t cell_width = *(volatile int32_t *)(frame + 0x10);
        uint32_t divisor = *(volatile uint32_t *)(FIELD(uint8_t *, self, 0xf0) + 0xc);
        cell_width = cell_width / (int32_t)divisor;
        *(volatile int32_t *)(frame + 0x10) = cell_width;
    }

    result = 0;
    for (type = 0; type < 20; type++) {
        int32_t *cell_pos;
        int32_t cell_x, cell_y, pointer_x, pointer_y, cell_width, cell_height;
        uint32_t edge;

        cell_pos = (int32_t *)(uintptr_t)CALL(TypeDialog_GetCellPos, self,
                (uint32_t)(uintptr_t)(frame + 0x20), (uint32_t)type);
        cell_x = *(volatile int32_t *)cell_pos;
        cell_y = *((volatile int32_t *)cell_pos + 1);

        pointer_x = *(volatile int32_t *)(frame + 0x14);
        if (pointer_x < cell_x) { result = (uint32_t)cell_x; continue; }

        cell_width = *(volatile int32_t *)(frame + 0x10);
        edge = (uint32_t)cell_x + (uint32_t)cell_width * 2u;
        if (pointer_x >= (int32_t)edge) { result = edge; continue; }

        pointer_y = *(volatile int32_t *)(frame + 0x18);
        if (pointer_y < cell_y) { result = (uint32_t)pointer_y; continue; }

        cell_height = *(volatile int32_t *)(frame + 0x1c);
        edge = (uint32_t)cell_y + (uint32_t)cell_height * 2u;
        if (pointer_y >= (int32_t)edge) { result = (uint32_t)pointer_y; continue; }

        self->selected = type;

        vtable = *(uint32_t **)input;
        {
            uint32_t clicked = CALL_THIS(vtable[11], input);
            if ((clicked & 0xffu) == 0) {
                uint32_t pressed = CALL(Keys_IsPressed, Keys_Object, KEY_CONFIRM);
                if ((pressed & 0xffu) == 0) {
                    result = pressed;
                    continue;
                }
            }
        }

        self->dialog.popup.done = 1;
        self->dialog.popup.answer = type;
        vtable = *(uint32_t **)input;
        CALL_THIS(vtable[6], input);
        return CALL(Sound_PlayMenu, 1);
    }
    return result;
}
