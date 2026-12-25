#include "../types/popup.h"

/* allocates a HUD item slot for id, binds it, clears its entry and returns the item object */
static uint32_t Hud_AllocBind(uint8_t *hud, uint32_t id)
{
    uint32_t slot = id;
    uint32_t allocator = FIELD(uint32_t, hud, 0x50);
    uint32_t allocator_vtbl = FIELD(uint32_t, (uint8_t *)(uintptr_t)allocator, 0);
    CALL_THIS(FIELD(uint32_t, (uint8_t *)(uintptr_t)allocator_vtbl, 0), (void *)(uintptr_t)allocator, &slot);
    uint32_t vtbl = FIELD(uint32_t, hud, 0);
    CALL_THIS(FIELD(uint32_t, (uint8_t *)(uintptr_t)vtbl, 8), (void *)(uintptr_t)hud, slot, 0xffffffff);
    uint32_t entries = FIELD(uint32_t, hud, 0x28);
    FIELD(uint32_t, (uint8_t *)(uintptr_t)entries, slot * 4) = 0;
    uint32_t items = FIELD(uint32_t, hud, 0x60);
    return FIELD(uint32_t, (uint8_t *)(uintptr_t)items, slot * 8 + 4);
}

static void Hud_Measure(uint32_t item, uint32_t *width, uint32_t *height)
{
    uint32_t vtbl = FIELD(uint32_t, (uint8_t *)(uintptr_t)item, 0);
    CALL_THIS(FIELD(uint32_t, (uint8_t *)(uintptr_t)vtbl, 0x38), (void *)(uintptr_t)item, width, height);
}

static uint32_t Hud_PosX(const DialogButton *self, uint32_t width)
{
    int32_t half = (int32_t)width / 2;
    return (uint32_t)self->control.x - (uint32_t)half + (uint32_t)self->control.origin_x;
}

static uint32_t Hud_PosY(const DialogButton *self, uint32_t height)
{
    int32_t half = (int32_t)height / 2;
    return (uint32_t)self->control.y - (uint32_t)half + (uint32_t)self->control.origin_y;
}

static uint32_t Hud_DrawW(uint32_t renderer, uint32_t item, uint32_t x, uint32_t y, uint32_t width)
{
    uint32_t vtbl = FIELD(uint32_t, (uint8_t *)(uintptr_t)renderer, 0);
    return CALL_THIS(FIELD(uint32_t, (uint8_t *)(uintptr_t)vtbl, 0x48),
                     (void *)(uintptr_t)renderer, item, x, y, width, 0, 0, 0);
}

static uint32_t Hud_Draw(uint32_t renderer, uint32_t item, uint32_t x, uint32_t y)
{
    uint32_t vtbl = FIELD(uint32_t, (uint8_t *)(uintptr_t)renderer, 0);
    return CALL_THIS(FIELD(uint32_t, (uint8_t *)(uintptr_t)vtbl, 0x4c),
                     (void *)(uintptr_t)renderer, item, x, y, 0, 0, 0);
}

/* draws the button: its picture, the frame pieces while it is hovered or pressed, and the growing highlight around the text */
GAME_FN(0x43e9c0, THISCALL, uint32_t, DialogButton_Draw, (DialogButton *self, uint32_t renderer))
{
    uint8_t *hud;
    uint32_t item, width, height;
    uint32_t x, y;
    uint32_t kind;

    hud = (uint8_t *)(uintptr_t)DialogButton_Pictures;
    item = Hud_AllocBind(hud, self->kind << 2);
    Hud_Measure(item, &width, &height);

    kind = self->kind;
    if (kind == 3) {
        if (self->hover_time != 0 || self->press_time != 0) {
            hud = (uint8_t *)(uintptr_t)DialogButton_Pictures;
            item = Hud_AllocBind(hud, 15);
            Hud_Measure(item, &width, &height);
            if (self->held == 0 && self->press_time == 0) {
                int32_t glow = (int32_t)((uint32_t)self->hover_time << 4);
                uint32_t glow_width;
                if (glow > 0x100)
                    glow = 0x100;
                glow_width = (uint32_t)glow;
                hud = (uint8_t *)(uintptr_t)DialogButton_Pictures;
                item = Hud_AllocBind(hud, self->kind * 4 + 3);
                x = Hud_PosX(self, width);
                y = Hud_PosY(self, height) + 3;
                Hud_DrawW(renderer, item, x, y, glow_width);
            } else {
                hud = (uint8_t *)(uintptr_t)DialogButton_Pictures;
                item = Hud_AllocBind(hud, self->kind * 4 + 4);
                x = Hud_PosX(self, width);
                y = Hud_PosY(self, height) + 3;
                Hud_Draw(renderer, item, x, y);
            }
        }
        hud = (uint8_t *)(uintptr_t)DialogButton_Pictures;
        item = Hud_AllocBind(hud, self->kind * 4 + 1);
        Hud_Measure(item, &width, &height);

        if (self->hover_time != 0 || self->press_time != 0) {
            hud = (uint8_t *)(uintptr_t)DialogButton_Pictures;
            item = Hud_AllocBind(hud, self->kind * 4 + 2);
            x = Hud_PosX(self, width);
            y = Hud_PosY(self, height) - 9;
            Hud_Draw(renderer, item, x, y);

            hud = (uint8_t *)(uintptr_t)DialogButton_Pictures;
            item = Hud_AllocBind(hud, self->kind * 4 + 2);
            x = Hud_PosX(self, width);
            y = Hud_PosY(self, height) + 0xe;
            Hud_Draw(renderer, item, x, y);
        } else {
            if (self->unknown_34 == 0) {
                hud = (uint8_t *)(uintptr_t)DialogButton_Pictures;
                item = Hud_AllocBind(hud, self->kind * 4 + 1);
                x = Hud_PosX(self, width);
                y = Hud_PosY(self, height) - 9;
                Hud_Draw(renderer, item, x, y);
            }
            hud = (uint8_t *)(uintptr_t)DialogButton_Pictures;
            item = Hud_AllocBind(hud, self->kind * 4 + 1);
            x = Hud_PosX(self, width);
            y = Hud_PosY(self, height) + 0xe;
            Hud_Draw(renderer, item, x, y);
        }

        if (self->press_time != 0)
            self->press_time -= 0x40;
        return 0;
    }

    if (self->press_time != 0) {
        self->press_time -= 0x20;
        hud = (uint8_t *)(uintptr_t)DialogButton_Pictures;
        item = Hud_AllocBind(hud, kind * 4 + 3);
        x = Hud_PosX(self, width);
        y = Hud_PosY(self, height);
        Hud_Draw(renderer, item, x, y);

        {
            int32_t step = (int32_t)(0xe0 - self->press_time) / 32;
            uint32_t text_id;
            if (step > 3)
                step = 3;
            text_id = (uint32_t)step + 0x11;

            hud = (uint8_t *)(uintptr_t)DialogButton_Pictures;
            item = Hud_AllocBind(hud, text_id);
            Hud_Measure(item, &width, &height);

            hud = (uint8_t *)(uintptr_t)DialogButton_Pictures;
            {
                uint32_t names = FIELD(uint32_t, hud, 8);
                uint32_t text_offset = FIELD(uint32_t, (uint8_t *)(uintptr_t)names, (self->kind << 5) + 0x14);
                item = Hud_AllocBind(hud, text_id);
                x = Hud_PosX(self, width) + text_offset;
                y = Hud_PosY(self, height);
                return Hud_Draw(renderer, item, x, y);
            }
        }
    }

    if (self->hover_time != 0) {
        if (self->held != 0) {
            hud = (uint8_t *)(uintptr_t)DialogButton_Pictures;
            item = Hud_AllocBind(hud, kind * 4 + 3);
        } else {
            hud = (uint8_t *)(uintptr_t)DialogButton_Pictures;
            item = Hud_AllocBind(hud, kind * 4 + 2);
        }
    } else {
        hud = (uint8_t *)(uintptr_t)DialogButton_Pictures;
        item = Hud_AllocBind(hud, kind * 4 + 1);
    }
    x = Hud_PosX(self, width);
    y = Hud_PosY(self, height);
    return Hud_Draw(renderer, item, x, y);
}
