#include "../types/asset_list.h"
#include "../types/dialogs.h"
#include "../types/game_mouse.h"
#include "../types/keys.h"
#include "../pictures.h"

/* highlights the type cell under the pointer and answers with it once the cell is clicked or KEY_CONFIRM is pressed */
GAME_FN(0x4420d0, THISCALL, uint32_t, TypeDialog_HandleInput, (TypeDialog *self, void *input))
{
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t result;
    uint8_t *object;

    VCALL(input, 4, frame + 0x14, frame + 0x18);

    self->shown = self->selected;
    self->selected = -1;

    result = VCALL(self, POPUP_HIT_TEST);
    if (!(uint8_t)result)
        return result;

    /* the shared object the type icons are held through, inside self->icons */
    object = FIELD(uint8_t *, self, 0x138);
    FIELD(volatile uint32_t, frame, 0x2c) = 1;
    VCALL(object, 0, frame + 0x2c);

    {
        uint32_t index = FIELD(volatile uint32_t, frame, 0x2c);
        VCALL((uint8_t *)self + 0xe8, ASSETLIST_USE, index, 0xffffffffu);

        index = FIELD(volatile uint32_t, frame, 0x2c);
        FIELD(volatile uint32_t *, self, 0x110)[index] = 0;

        index = FIELD(volatile uint32_t, frame, 0x2c);
        object = ((OwnedPtr *)self->icons.list.images.first)[index].ptr;
        PICTURE_SIZE((uint32_t)object, frame + 0x10, frame + 0x1c);
    }

    /* the strip is names[1].offset cells wide */
    int32_t width = FIELD(volatile int32_t, frame, 0x10);
    int32_t columns = FIELD(volatile int32_t, FIELD(uint8_t *, self, 0xf0), 0xc);
    FIELD(volatile int32_t, frame, 0x10) = width / columns;

    result = 0;
    for (int32_t type = 0; type < 20; type++) {
        volatile int32_t *cell = (volatile int32_t *)CALL(TypeDialog_GetCellPos, self, frame + 0x20, type);
        int32_t x = cell[0];
        int32_t y = cell[1];

        int32_t pointer_x = FIELD(volatile int32_t, frame, 0x14);
        if (pointer_x < x) {
            result = x;
            continue;
        }
        uint32_t right = x + FIELD(volatile int32_t, frame, 0x10) * 2;
        if (pointer_x >= (int32_t)right) {
            result = right;
            continue;
        }
        int32_t pointer_y = FIELD(volatile int32_t, frame, 0x18);
        if (pointer_y < y) {
            result = pointer_y;
            continue;
        }
        if (pointer_y >= y + FIELD(volatile int32_t, frame, 0x1c) * 2) {
            result = pointer_y;
            continue;
        }

        self->selected = type;

        if (!(uint8_t)VCALL(input, MOUSE_IS_PRESSED2)) {
            result = CALL(Keys_IsPressed, Keys_Object, KEY_CONFIRM);
            if (!(uint8_t)result)
                continue;
        }

        self->dialog.popup.done = 1;
        self->dialog.popup.answer = type;
        VCALL(input, 0x18);
        return CALL(Sound_PlayMenu, 1);
    }
    return result;
}
