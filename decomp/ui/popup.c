/* Base popup window: close, drag, fade */
#include "../types/game_mouse.h"
#include "../types/popup.h"

/* sets the vtable back to the base one and tail-calls the screen object destructor */
GAME_FN(0x43a590, THISCALL, uint32_t, Popup_Destruct, (Popup *self)) {
    self->vtbl = ADDR(Popup_Vtable);
    guest_shift(4);
    return CALL(ScreenObject_Destruct, self);
}

GAME_FN(0x43a5a0, THISCALL, void, Popup_SetSize, (Popup *self, uint32_t width, uint32_t height)) {
    self->width = width;
    self->height = height;
}

GAME_FN(0x43a5c0, THISCALL, uint8_t, Popup_IsIdle, (Popup *self))
{
    return 1;
}

GAME_FN(0x43a5d0, THISCALL, void, Popup_IgnoreInput, (Popup *self, uint32_t input)) {}

GAME_DELETE(0x43a5e0, Popup_Delete, Popup_Destruct)
GAME_EMPTY_INIT(0x43e070, Popup_StaticInit)

/* Closes with an answer for the duel. */
GAME_FN(0x43e0a0, THISCALL, uint32_t, Popup_Close, (Popup *self, uint32_t value)) {
    self->fade = -1;
    self->answer = value;
    CALL(Dialog_SetAnswer, value);
    return VCALL(self, POPUP_ON_CLOSING);
}

/* Tests whether the current cursor position lies inside a centered rectangle. */
GAME_FN(0x43e0d0, THISCALL, uint32_t, Popup_HitTest, (Popup *self))
{
    uint32_t mouse = (uint32_t)Mouse_Object;
    uint32_t get_position = *(uint32_t *)(*(uint32_t *)mouse + 4);
    uint8_t *frame = (uint8_t *)guest_frame();

    CALL_THIS(get_position, mouse,
              (uint32_t *)(frame + 0x0c),
              (uint32_t *)(frame + 0x10));

    int32_t width = self->width;
    int32_t centerX = self->x;
    int32_t height = self->height;
    int32_t centerY = self->y;

    int32_t halfW = width / 2;
    int32_t halfH = height / 2;

    int32_t top = (int32_t)((uint32_t)centerY - (uint32_t)halfH);
    int32_t bottom = (int32_t)((uint32_t)centerY + (uint32_t)halfH);
    int32_t left = (int32_t)((uint32_t)centerX - (uint32_t)halfW);
    int32_t right = (int32_t)((uint32_t)centerX + (uint32_t)halfW);

    int32_t x = *(int32_t *)(frame + 0x0c);
    if (left > x)
        return (uint32_t)x & 0xffffff00u;
    if (x >= right)
        return (uint32_t)x & 0xffffff00u;

    int32_t y = *(int32_t *)(frame + 0x10);
    if (top > y)
        return (uint32_t)y & 0xffffff00u;
    if (y >= bottom)
        return (uint32_t)y & 0xffffff00u;

    return ((uint32_t)y & 0xffffff00u) | 1u;
}

/* moves the window while the pointer holds it, and starts and stops the drag */
GAME_FN(0x43e140, THISCALL, uint8_t, Popup_Drag, (Popup *self)) {
    uint32_t fade = self->fade;
    if (fade != 0) return fade & ~0xffu;
    if (self->done) return CALL_THIS(*(uint32_t *)(self->vtbl + 0x18), self);

    GameMouse *mouse = Mouse_Object;
    int32_t x, y;
    CALL_THIS(*(uint32_t *)(mouse->vtbl + 4), mouse, &x, &y);

    if (self->dragging) {
        if ((CALL_THIS(*(uint32_t *)(mouse->vtbl + 0x0c), mouse) & 0xff) == 0) {
            self->dragging = 0;
            return 1;
        }
        int32_t new_y = y - self->drag_y;
        int32_t new_x = x - self->drag_x;
        int32_t width = self->width;
        self->y = new_y;
        self->x = new_x;
        int32_t limit = width / 4 + 0x320;
        if (new_x > limit) {
            self->x = limit;
        } else {
            limit = -(width / 4);
            if (new_x < limit) self->x = limit;
        }
        limit = self->height / 4 + 0x258;
        if (new_y > limit) {
            self->y = limit;
            return 1;
        }
        limit = -(self->height / 4);
        if (new_y < limit) self->y = limit;
        return 1;
    }

    VCALL(self, POPUP_HANDLE_INPUT, mouse);
    uint32_t idle = CALL_THIS(*(uint32_t *)(self->vtbl + 0x18), self);
    if ((idle & 0xff) == 0) return idle & ~0xffu;

    if ((VCALL(mouse, MOUSE_IS_PRESSED2) & 0xff) != 0) {
        int32_t offset_x = x - self->x;
        int32_t offset_y = y - self->y;
        self->dragging = 1;
        self->drag_x = offset_x;
        self->drag_y = offset_y;
        CALL_THIS(*(uint32_t *)(mouse->vtbl + 0x18), mouse);
    }
    return 1;
}

/* moves the open/close animation of a popup along, and closes it once the player has answered and it sits idle */
GAME_FN(0x43e280, THISCALL, void, Popup_UpdateFade, (Popup *self)) {
    if (self->fade != 0) {
        self->fade -= 0x20;
        if (self->fade == 0) {
            VCALL(self, POPUP_ON_OPENED);
        }
        if (self->fade <= -0x100) {
            VCALL(self, POPUP_ON_CLOSED);
            self->active = 0;
        }
    } else if (self->done) {
        if ((VCALL(self, POPUP_IS_IDLE) & 0xff) != 0) {
            CALL(Popup_Close, self, self->answer);
        }
    }
}

/* builds an empty popup: active screen object with the shared vtable, no answer, opening fade */
GAME_FN(0x43ff80, THISCALL, void *, Popup_Construct, (Popup *popup)) {
    CALL(ScreenObject_Construct, popup, 1);
    popup->vtbl = ADDR(Popup_Vtable);
    popup->answer = 0;
    popup->dragging = 0;
    popup->done = 0;
    popup->layer = 0x700;
    popup->fade = 0x100;
    return popup;
}
