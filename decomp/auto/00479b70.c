#include "../decomp.h"

/* constructor: sets up key-binding tables (keycode lists at +0x5cc and +0x7e0) and maps action ids to keys */
#define KB_MAP(a, p, v) CALL(KeyBindings_Add, self, (a), (p), (v))

/* The key bindings while typing into a text box. */
GAME_FN(0x479b70, THISCALL, uint32_t, TextKeys_Construct, (uint32_t self)) {
    uint32_t edi = self + 0x5cc;
    uint32_t ebx = self + 0x7e0;

    CALL(KeyBindings_Construct, self);
    CALL(DirectKeyboard_Construct, edi);
    CALL(Pad_Construct, ebx);
    FIELD(uint32_t, self, 0) = ADDR(TextKeys_Vtable);
    FIELD(uint32_t, self, 0x9f8) = self;
    CALL(KeyBindings_AddDevice, self, edi);
    {
        uint32_t vt = FIELD(uint32_t, ebx, 0);
        CALL_THIS(FIELD(uint32_t, vt, 0x18), ebx, 0xf);
    }
    CALL(KeyBindings_AddDevice, self, ebx);

    KB_MAP(0, edi, 1);
    KB_MAP(1, edi, 0xc8);
    KB_MAP(1, ebx, 0);
    KB_MAP(2, edi, 0xd0);
    KB_MAP(2, ebx, 1);
    KB_MAP(3, edi, 0xcb);
    KB_MAP(3, ebx, 2);
    KB_MAP(4, edi, 0xcd);
    KB_MAP(4, ebx, 3);
    KB_MAP(5, edi, 0x39);
    KB_MAP(6, edi, 0x1c);
    KB_MAP(6, edi, 0x9c);
    KB_MAP(6, ebx, 4);
    KB_MAP(7, edi, 0xf);
    KB_MAP(7, ebx, 0xa);
    KB_MAP(8, edi, 1);
    KB_MAP(8, ebx, 5);
    KB_MAP(9, edi, 0xe);
    KB_MAP(0xa, edi, 0xd3);
    KB_MAP(0xb, edi, 0xc7);
    KB_MAP(0xc, edi, 0xcf);
    KB_MAP(0xd, edi, 0x2a);
    KB_MAP(0xd, edi, 0x36);
    KB_MAP(0xe, edi, 0x3a);
    KB_MAP(0xf, edi, 0x2b);
    KB_MAP(0x11, edi, 2);
    KB_MAP(0x11, edi, 0x4f);
    KB_MAP(0x12, edi, 3);
    KB_MAP(0x12, edi, 0x50);
    KB_MAP(0x13, edi, 4);
    KB_MAP(0x13, edi, 0x51);
    KB_MAP(0x14, edi, 5);
    KB_MAP(0x14, edi, 0x4b);
    KB_MAP(0x15, edi, 6);
    KB_MAP(0x15, edi, 0x4c);
    KB_MAP(0x16, edi, 7);
    KB_MAP(0x16, edi, 0x4d);
    KB_MAP(0x17, edi, 8);
    KB_MAP(0x17, edi, 0x47);
    KB_MAP(0x18, edi, 9);
    KB_MAP(0x18, edi, 0x48);
    KB_MAP(0x19, edi, 0xa);
    KB_MAP(0x19, edi, 0x49);
    KB_MAP(0x10, edi, 0xb);
    KB_MAP(0x10, edi, 0x52);
    KB_MAP(0x2a, edi, 0x10);
    KB_MAP(0x30, edi, 0x11);
    KB_MAP(0x1e, edi, 0x12);
    KB_MAP(0x2b, edi, 0x13);
    KB_MAP(0x2d, edi, 0x14);
    KB_MAP(0x32, edi, 0x15);
    KB_MAP(0x2e, edi, 0x16);
    KB_MAP(0x22, edi, 0x17);
    KB_MAP(0x28, edi, 0x18);
    KB_MAP(0x29, edi, 0x19);
    KB_MAP(0x1a, edi, 0x1e);
    KB_MAP(0x2c, edi, 0x1f);
    KB_MAP(0x1d, edi, 0x20);
    KB_MAP(0x1f, edi, 0x21);
    KB_MAP(0x20, edi, 0x22);
    KB_MAP(0x21, edi, 0x23);
    KB_MAP(0x23, edi, 0x24);
    KB_MAP(0x24, edi, 0x25);
    KB_MAP(0x25, edi, 0x26);
    KB_MAP(0x33, edi, 0x2c);
    KB_MAP(0x31, edi, 0x2d);
    KB_MAP(0x1c, edi, 0x2e);
    KB_MAP(0x2f, edi, 0x2f);
    KB_MAP(0x1b, edi, 0x30);
    KB_MAP(0x27, edi, 0x31);
    KB_MAP(0x26, edi, 0x32);

    return self;
}
