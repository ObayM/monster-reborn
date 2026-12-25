/* Key bindings */
#include "../types/direct_input.h"
#include "../types/keys.h"

GAME_EMPTY_INIT(0x4797b0, GameKeys_StaticInit)

/* The key bindings of every action. */
GAME_FN(0x4797e0, THISCALL, uint32_t, GameKeys_Construct, (GameKeys *self)) {
    DirectKeyboard *keyboard = (DirectKeyboard *)((uint8_t *)self + 0x5cc);
    Pad *pad = (Pad *)((uint8_t *)self + 0x7e0);
#define BIND(action, device, key) CALL(KeyBindings_Add, self, (action), (device), (key))
    CALL(KeyBindings_Construct, self);
    CALL(DirectKeyboard_Construct, keyboard);
    CALL(Pad_Construct, pad);
    self->vtbl = ADDR(GameKeys_Vtable);
    Keys_Object = self;
    self->idle_frames = 0;
    CALL(KeyBindings_AddDevice, self, keyboard);
    VCALL(pad, PAD_GET_BUTTON_COUNT, 0xf);
    CALL(KeyBindings_AddDevice, self, pad);
    BIND(0, keyboard, 1);
    BIND(KEY_UP, keyboard, 0x48);
    BIND(KEY_UP, keyboard, 0xc8);
    BIND(KEY_UP, pad, 0);
    BIND(KEY_DOWN, keyboard, 0x50);
    BIND(KEY_DOWN, keyboard, 0xd0);
    BIND(KEY_DOWN, pad, 1);
    BIND(KEY_LEFT, keyboard, 0x4b);
    BIND(KEY_LEFT, keyboard, 0xcb);
    BIND(KEY_LEFT, pad, 2);
    BIND(KEY_RIGHT, keyboard, 0x4d);
    BIND(KEY_RIGHT, keyboard, 0xcd);
    BIND(KEY_RIGHT, pad, 3);
    BIND(5, keyboard, 0x39);
    BIND(KEY_CONFIRM, keyboard, 0x1c);
    BIND(KEY_CONFIRM, keyboard, 0x9c);
    BIND(KEY_CONFIRM, pad, 4);
    BIND(7, keyboard, 0x3b);
    BIND(8, keyboard, 0x3c);
    BIND(9, keyboard, 0x3d);
    BIND(0xa, keyboard, 0x3e);
    BIND(0xb, keyboard, 0x3f);
    BIND(0xc, keyboard, 0x40);
    BIND(0xd, keyboard, 0x41);
    BIND(0xe, keyboard, 0x42);
    BIND(0xf, keyboard, 0x43);
    BIND(0x10, keyboard, 0x44);
    BIND(0x11, keyboard, 0x57);
    BIND(0x12, keyboard, 0x58);
    BIND(0x13, keyboard, 0x47);
    BIND(0x13, keyboard, 0xf);
    BIND(KEY_CANCEL, keyboard, 1);
    BIND(KEY_CANCEL, keyboard, 0x52);
    BIND(KEY_CANCEL, pad, 5);
    BIND(KEY_SHIFT, keyboard, 0x2a);
    BIND(KEY_SHIFT, keyboard, 0x36);
    BIND(0x16, keyboard, 0x1d);
    BIND(0x16, keyboard, 0x9d);
    BIND(0x17, keyboard, 0xc9);
    BIND(0x18, keyboard, 0xd1);
    BIND(0x19, keyboard, 0x4a);
    BIND(0x19, pad, 7);
    BIND(0x1a, keyboard, 0x4e);
    BIND(0x1a, pad, 6);
    BIND(0x1d, pad, 0xa);
    BIND(0x1e, pad, 0xb);
    BIND(0x1b, pad, 8);
    BIND(0x1c, pad, 9);
#undef BIND
    return (uint32_t)self;
}

GAME_DELETE(0x479ad0, GameKeys_Delete, GameKeys_Destruct)

/* per-frame counter: increments, resets to 0 once any of the 88 actions reports a held key */
GAME_FN(0x479af0, THISCALL, void, GameKeys_Update, (GameKeys *self)) {
    CALL(KeyBindings_Update, self);
    self->idle_frames = self->idle_frames + 1;
    for (int32_t i = 0; i < 88; i++) {
        if ((uint8_t)CALL(Keys_IsHeld, self, i) != 0) {
            self->idle_frames = 0;
            return;
        }
    }
}

/* clears the disabled flag, asks about shift, then restores the flag */
GAME_FN(0x479b30, CDECLCALL, uint32_t, GameKeys_IsShiftHeld, (void)) {
    GameKeys *keys = Keys_Object;
    uint8_t old_disabled = keys->disabled;
    keys->disabled = 0;
    uint32_t held = CALL(Keys_IsHeld, keys, KEY_SHIFT);
    keys->disabled = old_disabled;
    return held & 0xff;
}
