/* Key bindings while typing */
#include "../types/direct_input.h"
#include "../types/keys.h"

/* constructor: sets up key-binding tables (keycode lists at +0x5cc and +0x7e0) and maps action ids to keys */
#define KB_MAP(a, p, v) CALL(KeyBindings_Add, self, (a), (p), (v))

/* The key bindings while typing into a text box. */
GAME_FN(0x479b70, THISCALL, uint32_t, TextKeys_Construct, (TextKeys *self)) {
    DirectKeyboard *keyboard = &FIELD(DirectKeyboard, self, 0x5cc);
    Pad *pad = &FIELD(Pad, self, 0x7e0);

    CALL(KeyBindings_Construct, self);
    CALL(DirectKeyboard_Construct, keyboard);
    CALL(Pad_Construct, pad);
    self->keys.vtbl = ADDR(TextKeys_Vtable);
    FIELD(uint32_t, self, 0x9f8) = (uint32_t)self;
    CALL(KeyBindings_AddDevice, self, keyboard);
    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, pad, 0), 0x18), pad, 0xf);
    CALL(KeyBindings_AddDevice, self, pad);

    KB_MAP(0, keyboard, 1);
    KB_MAP(1, keyboard, 0xc8);
    KB_MAP(1, pad, 0);
    KB_MAP(2, keyboard, 0xd0);
    KB_MAP(2, pad, 1);
    KB_MAP(3, keyboard, 0xcb);
    KB_MAP(3, pad, 2);
    KB_MAP(4, keyboard, 0xcd);
    KB_MAP(4, pad, 3);
    KB_MAP(5, keyboard, 0x39);
    KB_MAP(6, keyboard, 0x1c);
    KB_MAP(6, keyboard, 0x9c);
    KB_MAP(6, pad, 4);
    KB_MAP(7, keyboard, 0xf);
    KB_MAP(7, pad, 0xa);
    KB_MAP(8, keyboard, 1);
    KB_MAP(8, pad, 5);
    KB_MAP(9, keyboard, 0xe);
    KB_MAP(0xa, keyboard, 0xd3);
    KB_MAP(0xb, keyboard, 0xc7);
    KB_MAP(0xc, keyboard, 0xcf);
    KB_MAP(0xd, keyboard, 0x2a);
    KB_MAP(0xd, keyboard, 0x36);
    KB_MAP(0xe, keyboard, 0x3a);
    KB_MAP(0xf, keyboard, 0x2b);
    KB_MAP(0x11, keyboard, 2);
    KB_MAP(0x11, keyboard, 0x4f);
    KB_MAP(0x12, keyboard, 3);
    KB_MAP(0x12, keyboard, 0x50);
    KB_MAP(0x13, keyboard, 4);
    KB_MAP(0x13, keyboard, 0x51);
    KB_MAP(0x14, keyboard, 5);
    KB_MAP(0x14, keyboard, 0x4b);
    KB_MAP(0x15, keyboard, 6);
    KB_MAP(0x15, keyboard, 0x4c);
    KB_MAP(0x16, keyboard, 7);
    KB_MAP(0x16, keyboard, 0x4d);
    KB_MAP(0x17, keyboard, 8);
    KB_MAP(0x17, keyboard, 0x47);
    KB_MAP(0x18, keyboard, 9);
    KB_MAP(0x18, keyboard, 0x48);
    KB_MAP(0x19, keyboard, 0xa);
    KB_MAP(0x19, keyboard, 0x49);
    KB_MAP(0x10, keyboard, 0xb);
    KB_MAP(0x10, keyboard, 0x52);
    KB_MAP(0x2a, keyboard, 0x10);
    KB_MAP(0x30, keyboard, 0x11);
    KB_MAP(0x1e, keyboard, 0x12);
    KB_MAP(0x2b, keyboard, 0x13);
    KB_MAP(0x2d, keyboard, 0x14);
    KB_MAP(0x32, keyboard, 0x15);
    KB_MAP(0x2e, keyboard, 0x16);
    KB_MAP(0x22, keyboard, 0x17);
    KB_MAP(0x28, keyboard, 0x18);
    KB_MAP(0x29, keyboard, 0x19);
    KB_MAP(0x1a, keyboard, 0x1e);
    KB_MAP(0x2c, keyboard, 0x1f);
    KB_MAP(0x1d, keyboard, 0x20);
    KB_MAP(0x1f, keyboard, 0x21);
    KB_MAP(0x20, keyboard, 0x22);
    KB_MAP(0x21, keyboard, 0x23);
    KB_MAP(0x23, keyboard, 0x24);
    KB_MAP(0x24, keyboard, 0x25);
    KB_MAP(0x25, keyboard, 0x26);
    KB_MAP(0x33, keyboard, 0x2c);
    KB_MAP(0x31, keyboard, 0x2d);
    KB_MAP(0x1c, keyboard, 0x2e);
    KB_MAP(0x2f, keyboard, 0x2f);
    KB_MAP(0x1b, keyboard, 0x30);
    KB_MAP(0x27, keyboard, 0x31);
    KB_MAP(0x26, keyboard, 0x32);

    return (uint32_t)self;
}

GAME_DELETE(0x479f70, TextKeys_Delete, TextInput_Destruct)

/* per-frame counter at +0x9fc: reset to 0 if any of 0x34 inputs is active, else increments saturating at 0xff */
GAME_FN(0x479f90, THISCALL, uint32_t, TextKeys_Update, (uint8_t *self)) {
    CALL(KeyBindings_Update, self);
    for (int32_t action = 0; action < 0x34; action++) {
        uint32_t pressed = CALL(Keys_IsPressed, self, action);
        if ((uint8_t)pressed != 0) {
            ((TextKeys *)self)->idle_frames = 0;
            return pressed;
        }
    }
    uint32_t idle = ((TextKeys *)self)->idle_frames + 1;
    if (idle >= 0xff) {
        idle = 0xff;
    }
    ((TextKeys *)self)->idle_frames = idle;
    return idle;
}

GAME_EMPTY_INIT(0x479fe0, TextKeys_StaticInit)
