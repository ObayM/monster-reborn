#include "../types/deck_windows.h"

/* Updates the warning window's buttons and scroll bar, then the panel itself. */
GAME_FN(0x474fc0, THISCALL, uint32_t, WarningWindow_Update, (WarningWindow *self)) {
    uint32_t x = 0, y = 0;
    uint32_t vtable;
    int32_t page, count;

    CALL(Panel_GetPosition, self, &x, &y);
    self->panel.y = y;
    self->panel.x = x;

    if (self->panel.state == PANEL_OPEN) {
        uint8_t pressed = (uint8_t)CALL(Keys_IsPressed, (uint32_t)Game_Instance + 0x410, 0x14);
        if (pressed == 0) {
            uint32_t mouse = self->panel.mouse;
            uint32_t mouse_vtable = *(uint32_t *)(uintptr_t)mouse;
            pressed = (uint8_t)CALL_THIS(*(uint32_t *)(uintptr_t)(mouse_vtable + 0x28), mouse);
        }
        if (pressed != 0) {
            if (self->panel.unknown_c8 == 0) {
                uint32_t self_vtable = FIELD(uint32_t, self, 0);
                if ((uint8_t)CALL_THIS(*(uint32_t *)(uintptr_t)(self_vtable + 4), self) == 0) {
                    self->panel.progress = 0;
                    self->panel.state = PANEL_CLOSING;
                    CALL(PointerGlide_Start, Pointer_Object, self->panel.return_x, self->panel.return_y);
                }
            }
            CALL(Sound_Play, 0x10000002u, 0);
        }

        page = self->panel.page;
        if (WarningWindow_ButtonCounts[page] > 0) {
            uint8_t *button = (uint8_t *)self + 0x1e8;
            int32_t i = 0;
            for (;;) {
                uint32_t button_vtable = *(uint32_t *)button;
                uint32_t timing = *(uint32_t *)(button + 0x18);
                int32_t duration = *(int32_t *)(uintptr_t)(timing + 4);
                int32_t x_step = duration / 1000;
                int32_t y_step = duration % 1000;
                CALL_THIS(*(uint32_t *)(uintptr_t)(button_vtable + 0x10), button,
                          (uint32_t)self->panel.x + (uint32_t)x_step,
                          (uint32_t)self->panel.y + (uint32_t)y_step);
                button_vtable = *(uint32_t *)button;
                CALL_THIS(*(uint32_t *)(uintptr_t)(button_vtable + 8), button);
                i++;
                button += 0xc8;
                if (i >= WarningWindow_ButtonCounts[self->panel.page])
                    break;
            }
        }

        page = self->panel.page;
        count = WarningWindow_ButtonCounts[page];
        if (count > 0) {
            uint8_t *clicked = (uint8_t *)self + 0x2ac;
            int32_t j = 0;
            while (j < count) {
                if (*clicked != 0) {
                    FIELD(int32_t, self, 0x2b0u + (uint32_t)page * 4u) = j;
                    *(uint8_t *)((uint8_t *)self + (uint32_t)j * 200u + 0x2abu) = 0;
                    self->panel.progress = 0;
                    self->panel.state = PANEL_SWITCHING;
                    CALL(PointerGlide_Start, Pointer_Object, self->panel.return_x, self->panel.return_y);
                    CALL(Sound_Play, 0x10000001u, 0);
                    break;
                }
                j++;
                clicked += 0xc8;
            }
        }
    }

    if ((uint8_t)CALL(Keys_IsHeld, Keys_Object, 4) != 0 && self->scroll.shown) {
        int32_t value = (int32_t)((uint32_t)self->scroll.value + (uint32_t)self->scroll.unknown_60);
        int32_t maximum = self->scroll.maximum;
        if (value >= maximum)
            value = maximum;
        self->scroll.value = value;
    }
    if ((uint8_t)CALL(Keys_IsHeld, Keys_Object, 3) != 0 && self->scroll.shown) {
        int32_t value = (int32_t)((uint32_t)self->scroll.value - (uint32_t)self->scroll.unknown_60);
        int32_t minimum = self->scroll.minimum;
        if (value <= minimum)
            value = minimum;
        self->scroll.value = value;
    }
    if ((uint8_t)CALL(Keys_IsHeld, Keys_Object, 1) != 0 && self->scroll.shown) {
        int32_t value = self->scroll.value;
        if (value > self->scroll.minimum)
            value = (int32_t)((uint32_t)value - 1u);
        self->scroll.value = value;
    }
    if ((uint8_t)CALL(Keys_IsHeld, Keys_Object, 2) != 0 && self->scroll.shown) {
        int32_t value = self->scroll.value;
        if (value < self->scroll.maximum)
            value = (int32_t)((uint32_t)value + 1u);
        self->scroll.value = value;
    }

    vtable = FIELD(uint32_t, &self->scroll, 0);
    CALL_THIS(*(uint32_t *)(uintptr_t)(vtable + 4), &self->scroll,
              (uint32_t)self->panel.x + 0x11bu, (uint32_t)self->panel.y + 0x29u);
    vtable = FIELD(uint32_t, &self->scroll, 0);
    CALL_THIS(*(uint32_t *)(uintptr_t)(vtable + 0x34), &self->scroll);
    return CALL(Panel_Update, self);
}
