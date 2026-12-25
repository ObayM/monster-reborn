#include "../types/card_info.h"

/* has the text layout measure itself and shows the scroll bar when the text is taller than the panel */
GAME_FN(0x41b320, THISCALL, void, CardInfo_UpdateScrollBar, (CardInfo *self)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t *value_out = (uint32_t *)(frame + 8);
    uint32_t *spare_out = (uint32_t *)(frame + 0xc);

    uint8_t *layout = (uint8_t *)VCALL(&self->text_layout, 8);
    VCALL(layout, 0x38, spare_out, value_out);

    int32_t room = (int32_t)((uint32_t)self->bottom - (uint32_t)self->top);
    /* shown_card, read as its low 16 bits */
    if (CALL(Card_IsMonster, FIELD(uint16_t, self, 0x14)) != 0)
        room = (int32_t)((uint32_t)room + (0xffffffffu - (uint32_t)self->unknown_1b8));

    int32_t value = (int32_t)*value_out;
    if (value > room) {
        uint8_t *scroll = (uint8_t *)FIELD(uint32_t, self, 0x1dc);
        if (FIELD(uint8_t, scroll, 0x3c) != 1) {         /* shown */
            FIELD(uint8_t, scroll, 0x3c) = 1;
            FIELD(uint32_t, scroll, 0x34) = 0xffffffffu; /* drag_grab */
        }
        uint32_t overflow = (uint32_t)value - (uint32_t)room;
        FIELD(uint32_t, scroll, 0x58) = 0;               /* minimum */
        FIELD(uint32_t, scroll, 0x5c) = overflow;        /* maximum */
        FIELD(uint32_t, scroll, 0x34) = 0xffffffffu;     /* drag_grab */
        scroll = (uint8_t *)FIELD(uint32_t, self, 0x1dc);
        FIELD(uint32_t, scroll, 0x54) = 0;               /* value */
    } else {
        uint8_t *scroll = (uint8_t *)FIELD(uint32_t, self, 0x1dc);
        if (FIELD(uint8_t, scroll, 0x3c) != 0) {         /* shown */
            FIELD(uint8_t, scroll, 0x3c) = 0;
            FIELD(uint32_t, scroll, 0x34) = 0xffffffffu; /* drag_grab */
        }
    }
}
