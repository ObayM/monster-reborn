#include "../types/card_info.h"

/* per-frame scroll/selection adjust: moves the value at +0x54 within [+0x58, +0x5c] based on input */
static void ScrollStepUp(DetailScrollBar *scroll) {
    int32_t value = scroll->value - scroll->step;
    if (value < scroll->minimum) value = scroll->minimum;
    scroll->value = value;
}

static void ScrollStepDown(DetailScrollBar *scroll) {
    int32_t value = scroll->step + scroll->value;
    if (value > scroll->maximum) value = scroll->maximum;
    scroll->value = value;
}

GAME_FN(0x41b250, THISCALL, uint32_t, CardInfo_Scroll, (CardInfo *self)) {
    VCALL(self->scroll, 0x34);

    int32_t wheel = (int32_t)VCALL(Mouse_Object, 0x44);
    if (wheel > 0) {
        if (self->scroll->shown) ScrollStepUp(self->scroll);
    } else if (wheel < 0) {
        if (self->scroll->shown) ScrollStepDown(self->scroll);
    }

    if ((uint8_t)CALL(Keys_IsPressed, Keys_Object, 0x17) != 0) {
        DetailScrollBar *scroll = self->scroll;
        if (!scroll->shown) return (uint32_t)(uintptr_t)scroll;
        ScrollStepUp(scroll);
        return (uint32_t)(uintptr_t)scroll;
    }

    uint32_t pressed = CALL(Keys_IsPressed, Keys_Object, 0x18);
    if ((uint8_t)pressed == 0) return pressed;
    DetailScrollBar *scroll = self->scroll;
    if (!scroll->shown) return (uint32_t)(uintptr_t)scroll;
    ScrollStepDown(scroll);
    return (uint32_t)(uintptr_t)scroll;
}
