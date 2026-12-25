#include "../types/dialogs.h"
#include "../types/keys.h"
#include "../pictures.h"
#include "../types/surface.h"

/* finds the attribute icon under the pointer and picks it when confirmed, until enough are picked */
GAME_FN(0x442a70, THISCALL, void, AttributeDialog_HandleInput, (AttributeDialog *dialog, uint32_t mouse)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    uint8_t *self = (uint8_t *)dialog;
    int32_t i;

    VCALL(mouse, 0x04, frame + 0x18, frame + 0x1c);

    dialog->shown = dialog->current;
    dialog->current = -1;
    if (!(uint8_t)VCALL(dialog, POPUP_HIT_TEST)) {
        return;
    }

    uint32_t shared = FIELD(uint32_t, self, 0x138);
    FIELD(uint32_t, frame, 0x0c) = 0;
    VCALL(shared, 0x00, frame + 0x0c);

    VCALL(self + 0xe8, 0x08, FIELD(uint32_t, frame, 0x0c), 0xffffffff);
    FIELD(uint32_t *, self, 0x110)[FIELD(uint32_t, frame, 0x0c)] = 0;
    uint32_t picture = FIELD(uint32_t, FIELD(uint32_t, self, 0x148), FIELD(uint32_t, frame, 0x0c) * 8 + 4);
    VCALL(picture, SURFACE_GET_SIZE, frame + 0x14, frame + 0x20);
    /* the picture is a strip of icons, as many as the layout says */
    FIELD(int32_t, frame, 0x14) /= FIELD(int32_t, dialog->icons.list.names, 4);

    for (i = 0; i < 6; i++) {
        uint32_t spot = CALL(AttributeDialog_GetSlotPos, dialog, frame + 0x0c, i);
        int32_t x = FIELD(int32_t, frame, 0x18);
        int32_t left = FIELD(int32_t, spot, 0);
        int32_t top = FIELD(int32_t, spot, 4);
        if (x < left || x >= (int32_t)(left + FIELD(uint32_t, frame, 0x14) * 2)) {
            continue;
        }
        int32_t y = FIELD(int32_t, frame, 0x1c);
        if (y < top || y >= (int32_t)(top + FIELD(uint32_t, frame, 0x20) * 2)) {
            continue;
        }

        uint32_t allowed = dialog->allowed;
        dialog->current = i;
        if (allowed & (1u << (i & 31))) {
            uint32_t confirmed = VCALL(mouse, 0x2c);
            if (!(uint8_t)confirmed) {
                confirmed = CALL(Keys_IsPressed, Keys_Object, KEY_CONFIRM);
            }
            if ((uint8_t)confirmed) {
                goto chosen;
            }
        }
    }
    return;

chosen:;
    uint32_t allowed = dialog->allowed;
    uint32_t bit = 1u << (i & 31);
    uint32_t picked = dialog->picked;
    uint32_t answer = dialog->dialog.popup.answer;

    dialog->chosen_time = 0;
    answer |= bit;
    picked++;
    dialog->allowed = allowed ^ bit;
    uint32_t wanted = dialog->wanted;
    dialog->dialog.popup.answer = answer;
    dialog->picked = picked;
    if (picked == wanted) {
        dialog->dialog.popup.done = 1;
        dialog->dialog.popup.answer = answer;
    }

    VCALL(mouse, 0x18);
    CALL(Sound_PlayMenu, 1);
}
