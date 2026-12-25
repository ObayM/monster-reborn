/* Mouse buttons, position, clicks */
#include "../types/mouse.h"

/* constructor: sets vtable, clears the button flags, registers with the window handlers */
GAME_FN(0x54adc0, THISCALL, uint32_t, Mouse_Construct, (Mouse *self)) {
    self->vtbl = ADDR(Mouse_Vtable);
    self->no_clip = 0;
    self->right = 0;
    self->left = 0;
    self->old_right = 0;
    self->old_left = 0;
    CALL(WindowHandlers_AddForCurrentThread, (uint32_t)self);
    return (uint32_t)self;
}

GAME_DELETE(0x54adf0, Mouse_Delete, Mouse_Destruct)

/* installs the vtable at Mouse_Vtable, then runs the base initializer on this */
GAME_FN(0x54ae10, THISCALL, uint32_t, Mouse_Destruct, (Mouse *self)) {
    self->vtbl = ADDR(Mouse_Vtable);
    return CALL(WindowHandlers_RemoveForCurrentThread, self);
}

/* Gets the mouse cursor position relative to the client area; clears two flag bytes if it is outside it */
GAME_FN(0x54ae20, THISCALL, uint32_t, Mouse_GetClientPos, (uint8_t *self, int32_t *outX, int32_t *outY)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    volatile int32_t *cursor = (volatile int32_t *)(frame + 0x0c);   /* POINT */
    volatile int32_t *origin = (volatile int32_t *)(frame + 0x14);   /* POINT */
    volatile int32_t *rect = (volatile int32_t *)(frame + 0x1c);     /* RECT */
    volatile int32_t *voutX = (volatile int32_t *)outX;
    volatile int32_t *voutY = (volatile int32_t *)outY;
    volatile uint8_t *vself = (volatile uint8_t *)self;
    uint32_t hwnd;

    origin[0] = 0;
    origin[1] = 0;
    WIN32(GetCursorPos, (uint32_t)(void *)cursor);
    if ((CALL(Window_GetFullscreen) & 0xff) != 0) {
        *voutX = cursor[0];
        *voutY = cursor[1];
        return 0;
    }
    hwnd = CALL(WinApp_GetCurrentWindow);
    WIN32(ClientToScreen, hwnd, (uint32_t)(void *)origin);
    *voutX = cursor[0] - origin[0];
    *voutY = cursor[1] - origin[1];
    if (vself[8] == 0) {
        WIN32(ScreenToClient, hwnd, (uint32_t)(void *)cursor);
        WIN32(GetClientRect, hwnd, (uint32_t)(void *)rect);
        if (cursor[0] < 0 || rect[2] <= cursor[0] || cursor[1] < 0 || rect[3] <= cursor[1]) {
            vself[5] = 0;
            vself[4] = 0;
        }
    }
    return 0;
}

/* moves the cursor to (x, y), offsetting by the window's client origin unless the check function says otherwise */
GAME_FN(0x54aef0, STDCALL, uint32_t, Mouse_SetCursorPos, (int32_t x, int32_t y)) {
    int32_t pt[2];
    uint32_t hwnd;

    pt[0] = 0;
    pt[1] = 0;
    if ((uint8_t)CALL(Window_GetFullscreen) != 0) {
        WIN32(SetCursorPos, x, y);
        return 0;
    }
    hwnd = CALL(WinApp_GetCurrentWindow);
    WIN32(ClientToScreen, hwnd, (uint32_t)pt);
    WIN32(SetCursorPos, x + pt[0], pt[1] + y);
    return 0;
}

/* refreshes the button flags, then reports them as a bitmask */
GAME_FN(0x54af60, THISCALL, uint32_t, Mouse_Read, (Mouse *self, uint32_t a, uint32_t b, int32_t *out)) {
    CALL(Mouse_GetClientPos, self, a, b);
    *out = 0;
    if (self->right != 0) {
        *out = 1;
    }
    if (self->left != 0) {
        *out = *out + 2;
    }
    return 0;
}

/* byte getter at offset 0x4 */
GAME_FN(0x54afa0, THISCALL, uint8_t, Mouse_IsRightDown, (Mouse *self)) {
    return self->right;
}

/* byte getter at offset 0x5 */
GAME_FN(0x54afb0, THISCALL, uint8_t, Mouse_IsLeftDown, (Mouse *self)) {
    return self->left;
}

/* Keeps the buttons even when the cursor is outside the window. */
GAME_FN(0x54afc0, THISCALL, void, Mouse_SetNoClip, (Mouse *self, uint32_t value)) {
    self->no_clip = (uint8_t)value;
}

/* reports two "just turned on" transition flags and latches the current input states */
GAME_FN(0x54afd0, THISCALL, void, Mouse_TakeNewPresses, (Mouse *self, uint8_t *outLeft, uint8_t *outRight)) {
    *outLeft = (self->old_left == 0 && self->left != 0);
    *outRight = (self->old_right == 0 && self->right != 0);
    self->old_left = self->left;
    self->old_right = self->right;
}

/* clears the old press flags */
GAME_FN(0x54b020, THISCALL, void, Mouse_ForgetPresses, (Mouse *self)) {
    self->old_right = 0;
    self->old_left = 0;
}

/* mouse message handler: keeps the current button state in the Mouse fields */
GAME_FN(0x54b030, THISCALL, uint32_t, Mouse_TrackButtons, (Mouse *self, uint32_t hwnd, uint32_t msg, uint32_t wparam, uint32_t lparam)) {
    switch (msg) {
    case 0x200:
        self->left = wparam & 1;
        self->right = (wparam >> 1) & 1;
        break;
    case 0x201:
        self->left = 1;
        return 0;
    case 0x202:
        self->left = 0;
        return 0;
    case 0x204:
        self->right = 1;
        return 0;
    case 0x205:
        self->right = 0;
        return 0;
    }
    return 0;
}

/* constructor: runs the base constructor, installs the vtable and zeroes the fields */
GAME_FN(0x54b0a0, THISCALL, uint32_t, MouseState_Construct, (MouseState *self)) {
    CALL(Mouse_Construct, self);
    self->mouse.vtbl = ADDR(MouseState_Vtable);
    self->right_now = 0;
    self->left_now = 0;
    self->buttons = 0;
    self->y = 0;
    self->x = 0;
    self->locked_for = 2;
    return (uint32_t)self;
}

GAME_DELETE(0x54b0d0, MouseState_Delete, MouseState_Destruct)

/* destructor: sets the vtable back to the most derived one, then cleans up the base */
GAME_FN(0x54b0f0, THISCALL, uint32_t, MouseState_Destruct, (MouseState *self)) {
    self->mouse.vtbl = ADDR(MouseState_Vtable);
    return CALL(Mouse_Destruct, self);
}

/* per-frame update: counts down the lock, saves the old buttons, reads the new ones */
GAME_FN(0x54b100, THISCALL, uint32_t, MouseState_Update, (MouseState *self)) {
    if (self->locked_for != 0) {
        self->locked_for = self->locked_for - 1;
    }
    self->mouse.old_left = self->left_now;
    self->mouse.old_right = self->right_now;
    if (CALL(Mouse_Read, self, &self->x, &self->y, &self->buttons) != 0) {
        self->left_now = 0;
        self->right_now = 0;
        return 1;
    }
    self->right_now = self->buttons & 1;
    self->left_now = (self->buttons >> 1) & 1;
    return 0;
}

/* writes the cursor position into caller-supplied output pointers */
GAME_FN(0x54b160, THISCALL, uint32_t, MouseState_GetPos, (MouseState *self, uint32_t *out_x, uint32_t *out_y)) {
    *out_x = self->x;
    *out_y = self->y;
    return 0;
}

/* stores the cursor position and moves the real cursor too */
GAME_FN(0x54b180, THISCALL, uint32_t, MouseState_SetPos, (MouseState *self, int32_t x, int32_t y)) {
    self->x = x;
    self->y = y;
    return CALL(Mouse_SetCursorPos, x, y);
}

GAME_FN(0x54b1a0, THISCALL, uint8_t, MouseState_IsLeftDown, (MouseState *self)) {
    return self->left_now;
}

/* writes position and button state into caller-supplied output pointers */
GAME_FN(0x54b1b0, THISCALL, uint32_t, MouseState_Get, (MouseState *self, uint32_t *out_x, uint32_t *out_y, uint32_t *out_buttons)) {
    *out_x = self->x;
    *out_y = self->y;
    *out_buttons = self->buttons;
    return 0;
}

/* which buttons are down now and weren't in the last frame */
GAME_FN(0x54b1d0, THISCALL, uint32_t, MouseState_GetClicks, (MouseState *self, uint8_t *out_left, uint8_t *out_right))
{
    *out_right = !self->mouse.old_right && self->right_now;
    return *out_left = !self->mouse.old_left && self->left_now;
}

GAME_FN(0x54b220, THISCALL, uint32_t, MouseState_IsRightClicked, (MouseState *self)) {
    return !self->mouse.old_right && self->right_now && self->locked_for == 0;
}

GAME_FN(0x54b240, THISCALL, uint32_t, MouseState_IsLeftClicked, (MouseState *self)) {
    return !self->mouse.old_left && self->left_now && self->locked_for == 0;
}

/* writes 1 to out_right and out_left for each button that was pressed last frame and is up now */
GAME_FN(0x54b260, THISCALL, uint32_t, MouseState_GetReleases, (MouseState *self, uint8_t *out_left, uint8_t *out_right)) {
    *out_right = (self->mouse.old_right != 0 && self->right_now == 0);

    if (self->mouse.old_left != 0 && self->left_now == 0) {
        *out_left = 1;
        return 1;
    }

    *out_left = 0;
    return 0;
}

/* true once the right button has been let go and a new click can come */
GAME_FN(0x54b2b0, THISCALL, uint32_t, MouseState_IsRightReleased, (MouseState *mouse)) {
    if (FIELD(uint8_t, mouse, 0x6) != 0 && mouse->right_now == 0 && mouse->locked_for == 0) {
        return 1;
    }
    return 0;
}

/* true once the left button has been let go and a new click can come */
GAME_FN(0x54b2d0, THISCALL, uint32_t, MouseState_IsLeftReleased, (MouseState *mouse)) {
    return mouse->mouse.old_left != 0 && mouse->left_now == 0 && mouse->locked_for == 0;
}

/* forget the current and remembered state of both buttons */
GAME_FN(0x54b2f0, THISCALL, void, MouseState_ClearButtons, (MouseState *mouse)) {
    mouse->mouse.old_right = 0;
    mouse->mouse.old_left = 0;
    mouse->right_now = 0;
    mouse->left_now = 0;
}

GAME_FN(0x54b300, THISCALL, uint32_t, MouseState_IsLocked, (MouseState *self)) {
    return self->locked_for != 0;
}

GAME_EMPTY_INIT(0x54b310, Mouse_StaticInit1)
GAME_EMPTY_INIT(0x54b340, Mouse_StaticInit2)
