#include "../types/duel_list.h"
#include "../types/keys.h"

/* per-frame update: counts frames, handles the four direction keys to move the selection or
 * scroll the list, and refreshes the five shown card objects with their position */
GAME_FN(0x43b0f0, THISCALL, void, DuelList_Update, (DuelList *self)) {
    CALL(Popup_UpdateFade, self);
    if (self->popup.fade != 0) return;

    uint32_t frames = self->frames;
    uint8_t done = self->popup.done;
    self->frames = frames + 1;
    if (done != 0) return;

    uint8_t any_key = 0;
    if (CALL(Keys_IsPressed, Keys_Object, KEY_UP) & 0xff) any_key = 1;
    else if (CALL(Keys_IsPressed, Keys_Object, KEY_LEFT) & 0xff) any_key = 1;
    else if (CALL(Keys_IsPressed, Keys_Object, KEY_DOWN) & 0xff) any_key = 1;
    else if (CALL(Keys_IsPressed, Keys_Object, KEY_RIGHT) & 0xff) any_key = 1;

    if (CALL(Keys_IsPressed, Keys_Object, KEY_RIGHT) & 0xff) {
        if (self->selected_slot == 4) {
            if (self->scroll.shown != 0) {
                int32_t value = self->scroll.value;
                int32_t maximum = self->scroll.maximum;
                self->scroll.value = value + (value < maximum ? 1 : 0);
            }
            CALL(DuelField_ResetHover);
        } else {
            int32_t index = self->selected_slot;
            int32_t last = (int32_t)CALL(DuelList_GetCount, self) - 1;
            if (index < last) {
                self->selected_slot = index + 1;
            }
        }
    }

    if (CALL(Keys_IsPressed, Keys_Object, KEY_LEFT) & 0xff) {
        if (self->selected_slot == 0) {
            if (self->scroll.shown != 0) {
                int32_t value = self->scroll.value;
                int32_t minimum = self->scroll.minimum;
                self->scroll.value = value - (value > minimum ? 1 : 0);
            }
            CALL(DuelField_ResetHover);
        } else {
            self->selected_slot--;
        }
    }

    if (any_key) {
        CALL(DuelList_PointAtSlot, self, self->selected_slot);
    }

    /* the original passes a pointer to its own 8-byte stack local at [esp_after_prologue+4] */
    uint8_t *out_slot = (uint8_t *)guest_frame() + 4;

    for (uint32_t i = 0; i < 5; i++) {
        void *card = self->slots[i].obj;
        if (card == NULL) continue;

        uint32_t *pos = (uint32_t *)CALL(DuelList_GetSlotPos, self, out_slot, i);
        uint32_t x = pos[0];
        uint32_t y = pos[1];
        FIELD(uint32_t, card, 0x3c) = y;
        FIELD(uint32_t, card, 0x38) = x;
        FIELD(uint32_t, card, 0x28) = x;
        FIELD(uint32_t, card, 0x30) = x;
        FIELD(uint8_t, card, 0x22) = 1;
        FIELD(uint32_t, card, 0x2c) = y;
        FIELD(uint32_t, card, 0x34) = y;
    }
}
