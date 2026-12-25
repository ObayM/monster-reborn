#include "../decomp.h"

/* The key bindings of every action. */
GAME_FN(0x4797e0, THISCALL, uint32_t, GameKeys_Construct, (uint32_t *self)) {
    uint32_t this_ = (uint32_t)self;
    uint32_t a = this_ + 0x5cc;
    uint32_t b = this_ + 0x7e0;
#define BIND(x, w, c) CALL(KeyBindings_Add, this_, (x), (w), (c))
    CALL(KeyBindings_Construct, this_);
    CALL(DirectKeyboard_Construct, a);
    CALL(Pad_Construct, b);
    FIELD(uint32_t, self, 0) = ADDR(GameKeys_Vtable);
    Keys_Object = (GameKeys *)(this_);
    FIELD(uint32_t, self, 0x9f8) = 0;
    CALL(KeyBindings_AddDevice, this_, a);
    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, b, 0), 0x18), b, 0xf);
    CALL(KeyBindings_AddDevice, this_, b);
    BIND(0, a, 1);
    BIND(1, a, 0x48);
    BIND(1, a, 0xc8);
    BIND(1, b, 0);
    BIND(2, a, 0x50);
    BIND(2, a, 0xd0);
    BIND(2, b, 1);
    BIND(3, a, 0x4b);
    BIND(3, a, 0xcb);
    BIND(3, b, 2);
    BIND(4, a, 0x4d);
    BIND(4, a, 0xcd);
    BIND(4, b, 3);
    BIND(5, a, 0x39);
    BIND(6, a, 0x1c);
    BIND(6, a, 0x9c);
    BIND(6, b, 4);
    BIND(7, a, 0x3b);
    BIND(8, a, 0x3c);
    BIND(9, a, 0x3d);
    BIND(0xa, a, 0x3e);
    BIND(0xb, a, 0x3f);
    BIND(0xc, a, 0x40);
    BIND(0xd, a, 0x41);
    BIND(0xe, a, 0x42);
    BIND(0xf, a, 0x43);
    BIND(0x10, a, 0x44);
    BIND(0x11, a, 0x57);
    BIND(0x12, a, 0x58);
    BIND(0x13, a, 0x47);
    BIND(0x13, a, 0xf);
    BIND(0x14, a, 1);
    BIND(0x14, a, 0x52);
    BIND(0x14, b, 5);
    BIND(0x15, a, 0x2a);
    BIND(0x15, a, 0x36);
    BIND(0x16, a, 0x1d);
    BIND(0x16, a, 0x9d);
    BIND(0x17, a, 0xc9);
    BIND(0x18, a, 0xd1);
    BIND(0x19, a, 0x4a);
    BIND(0x19, b, 7);
    BIND(0x1a, a, 0x4e);
    BIND(0x1a, b, 6);
    BIND(0x1d, b, 0xa);
    BIND(0x1e, b, 0xb);
    BIND(0x1b, b, 8);
    BIND(0x1c, b, 9);
#undef BIND
    return this_;
}
