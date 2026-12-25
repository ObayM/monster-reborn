#include "../types/tutorial.h"

/* updates field-tracking state and publishes the resulting action to the global output object */
GAME_FN(0x48d720, THISCALL, uint32_t, Tutorial_Update, (Tutorial *self)) {
    uint8_t *frame = (uint8_t *)guest_frame();

    uint8_t *balloon_ui = self->balloon.text_layout;
    uint32_t method = *(volatile uint32_t *)(*(volatile uint32_t *)balloon_ui + 0x14);
    uint32_t result = CALL_THIS(method, balloon_ui);
    self->bust_up.unknown_24 = ((uint8_t)result == 0) ? 1u : 0u;

    int32_t value;
    if ((int32_t)*(volatile uint32_t *)&self->balloon.unknown_c0 < 4) {
        if (*(volatile uint8_t *)&self->bust_up.shown == 0) {
            value = -1;
        } else {
            uint32_t late = ((int32_t)*(volatile uint32_t *)&self->balloon.y < 300) ? 1u : 0u;
            uint32_t side = *(volatile uint32_t *)&self->bust_up.side;
            value = (int32_t)(late + side * 2u);
        }
        *(volatile uint32_t *)&self->balloon.unknown_c0 = (uint32_t)value;
    }

    uint32_t ctx = Cursor_CardObject;
    if (ctx != 0) {
        if (*(volatile uint32_t *)&self->allowed_places != 0) {
            uint16_t *spot = (uint16_t *)(uintptr_t)CALL(CardView_GetSpot, ctx, (uint16_t *)(frame + 0xc));
            *(volatile uint16_t *)(frame + 0xc) = *(volatile uint16_t *)spot;
            uint32_t word = *(volatile uint32_t *)(frame + 0xc) & 0xffffu;
            uint32_t index = ((word >> 6) & 0xffu) + ((word >> 1) & 0x1fu) + ((word & 1u) << 4);
            if (*(volatile uint32_t *)&self->allowed_places & (1u << (index & 31u))) {
                CardView_HoverGlow = 1;
                if (CALL(Input_HasConfirm) != 0) {
                    CALL(Dialog_SetAnswer, index);
                    *(volatile uint32_t *)&self->allowed_places = 0;
                }
            }
        }
        if (*(volatile uint32_t *)&self->unknown_18 != 0) {
            uint16_t *spot = (uint16_t *)(uintptr_t)CALL(CardView_GetSpot, ctx, (uint16_t *)(frame + 0xc));
            uint16_t diff = (uint16_t)(*(volatile uint16_t *)spot ^ FIELD(volatile uint16_t, self, 0x10));
            if ((diff & 0x3fffu) == 0) {
                uint32_t object = Pointer_Object;
                CardView_HoverGlow = 1;
                uint32_t chosen = *(volatile uint32_t *)&self->unknown_18;
                *(volatile uint32_t *)((uint8_t *)(uintptr_t)object + 0x108) = chosen;
                *(volatile uint8_t *)((uint8_t *)(uintptr_t)object + 0x10c) = 1;
                return object;
            }
        }
    }

    uint32_t object = Pointer_Object;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)object + 0x108) = 0;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)object + 0x10c) = 1;
    return object;
}
