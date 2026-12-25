/* Mouse with wheel and click edges */
#include "../types/game_mouse.h"

/* destructor: this class adds nothing to MouseState, so it only sets its own vtable */
GAME_FN(0x40fa00, THISCALL, uint32_t, GameMouse_Destruct, (GameMouse *self)) {
    self->vtbl = ADDR(GameMouse_Vtable);
    return CALL(MouseState_Destruct, self);
}

/* once per frame: shifts the wheel history, clears the consumed flag, counts still frames */
GAME_FN(0x40fa10, THISCALL, uint32_t, GameMouse_Update, (GameMouse *self)) {
    int32_t old_wheel = self->wheel;
    int32_t old_x = self->x;
    int32_t old_y = self->y;
    uint32_t old_buttons = self->buttons;
    self->wheel = self->next_wheel;
    self->consumed = 0;
    self->last_wheel = old_wheel;
    self->still_frames = self->still_frames + 1;
    CALL(MouseState_Update, self);
    if (self->x != old_x || self->y != old_y || self->buttons != old_buttons) {
        self->still_frames = 0;
    }
    return 0;
}

/* asks the mouse's class for its two press states and stores them through the out pointers */
GAME_FN(0x40fa60, THISCALL, uint32_t, GameMouse_GetPresses, (GameMouse *self, uint8_t *out_first, uint8_t *out_second)) {
    uint32_t first = VCALL(self, MOUSE_IS_PRESSED2);
    *(volatile uint8_t *)(*(uint8_t * volatile *)(guest_frame() + 0x8)) = (uint8_t)first;

    uint32_t second = VCALL(self, MOUSE_IS_PRESSED1);
    *(volatile uint8_t *)(*(uint8_t * volatile *)(guest_frame() + 0xc)) = (uint8_t)second;
    return second;
}

/* right button pressed this frame, unless the press was already consumed */
GAME_FN(0x40fa80, THISCALL, uint32_t, GameMouse_IsPressed1, (GameMouse *self)) {
    if (self->consumed)
        return 0;
    return (uint8_t)CALL(MouseState_IsRightClicked, self) != 0;
}

/* left button pressed this frame, unless the press was already consumed */
GAME_FN(0x40faa0, THISCALL, uint32_t, GameMouse_IsPressed2, (GameMouse *self)) {
    if (self->consumed)
        return 0;
    return (uint8_t)CALL(MouseState_IsLeftClicked, self) != 0;
}

/* reads the two release slots of the vtable into the two output bytes */
GAME_FN(0x40fac0, THISCALL, void, GameMouse_GetReleases, (GameMouse *self, uint8_t *out_released2, uint8_t *out_released1)) {
    *out_released2 = (uint8_t)VCALL(self, MOUSE_IS_RELEASED2);
    *out_released1 = (uint8_t)VCALL(self, MOUSE_IS_RELEASED1);
}

/* right button released this frame, unless the press was already consumed */
GAME_FN(0x40fae0, THISCALL, uint32_t, GameMouse_IsReleased1, (GameMouse *self)) {
    if (self->consumed)
        return 0;
    return (uint8_t)CALL(MouseState_IsRightReleased, self) != 0;
}

/* left button released this frame, unless the press was already consumed */
GAME_FN(0x40fb00, THISCALL, uint32_t, GameMouse_IsReleased2, (GameMouse *self)) {
    if (self->consumed)
        return 0;
    return (uint8_t)CALL(MouseState_IsLeftReleased, self) != 0;
}

/* how far the wheel moved since the last EndWheelMove */
GAME_FN(0x40fb20, THISCALL, int32_t, GameMouse_GetWheelMove, (GameMouse *self)) {
    return self->wheel - self->last_wheel;
}

/* closes out the wheel move: the current position becomes the baseline for the next one */
GAME_FN(0x40fb30, THISCALL, uint32_t, GameMouse_EndWheelMove, (GameMouse *self)) {
    self->last_wheel = self->wheel;
    return (uint32_t)self->wheel;
}

/* swallows the presses of this frame */
GAME_FN(0x40fb40, THISCALL, void, GameMouse_Consume, (GameMouse *self)) {
    self->consumed = 1;
}

GAME_DELETE(0x40fb50, GameMouse_Delete, GameMouse_Destruct)
GAME_EMPTY_INIT(0x47fbc0, GameMouse_StaticInit)

/* window-procedure wrapper: handles WM_NCACTIVATE and WM_MOUSEWHEEL, forwards all other messages */
GAME_FN(0x47fbf0, THISCALL, uint32_t, GameMouse_OnMessage,
        (GameMouse *self, uint32_t hwnd, uint32_t msg, uint32_t wparam, uint32_t lparam))
{
    if (msg == 0x86) {
        if (wparam != 0) {
            CALL(Font_SetShadowColor, self, 2);
        }
        return 0;
    }
    if (msg == 0x20a) {
        int16_t delta = (int16_t)(uint16_t)(wparam >> 16);
        self->next_wheel += delta > 0 ? 1 : -1;
        return 0;
    }
    return CALL(Mouse_TrackButtons, self, hwnd, msg, wparam, lparam);
}
