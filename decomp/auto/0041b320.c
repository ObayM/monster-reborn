#include "../types/card_info.h"

/* has the text layout measure itself and shows the scroll bar when the text is taller than the panel */
GAME_FN(0x41b320, THISCALL, void, CardInfo_UpdateScrollBar, (CardInfo *self)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    int32_t *height = (int32_t *)(frame + 8);
    uint32_t *width = (uint32_t *)(frame + 0xc);

    void *layout = (void *)VCALL(&self->text_layout, 8);
    VCALL(layout, 0x38, width, height);

    int32_t room = self->bottom - self->top;
    if (CALL(Card_IsMonster, (uint16_t)self->shown_card) != 0)
        room -= self->unknown_1b8 + 1;

    int32_t needed = *height;
    if (needed > room) {
        DetailScrollBar *scroll = self->scroll;
        if (scroll->shown != 1) {
            scroll->shown = 1;
            scroll->drag_grab = -1;
        }
        scroll->minimum = 0;
        scroll->maximum = needed - room;
        scroll->drag_grab = -1;
        self->scroll->value = 0;
    } else {
        DetailScrollBar *scroll = self->scroll;
        if (scroll->shown != 0) {
            scroll->shown = 0;
            scroll->drag_grab = -1;
        }
    }
}
