#include "../decomp.h"

/* Constructor for an effect text layer: initializes base parts, builds two strings, forwards a combined string to a virtual method, and cleans up temporaries. */
GAME_FN(0x455d90, THISCALL, uint32_t, SpinLabel_Construct, (uint8_t *self)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    uint8_t *sub = self + 0x14;
    uint32_t v[4];
    uint32_t s1, s2, fn;
    uint8_t b;

    CALL(ScreenObject_Construct, self, 4);
    FIELD(uint32_t, self, 0x10) = 0;
    CALL(AssetList_Construct, sub);

    b = ORIG_STACK(uint8_t, 0x12);

    FIELD(uint8_t, sub, 0x5c) = b;
    FIELD(uint32_t, sub, 0x60) = 0;
    FIELD(uint32_t, sub, 0x64) = 0;
    FIELD(uint32_t, sub, 0x68) = 0;
    FIELD(uint8_t, sub, 0x6c) = 0;
    FIELD(uint32_t, sub, 0x78) = 0;
    FIELD(uint32_t, sub, 0x74) = 0;
    FIELD(uint32_t, sub, 0x70) = 0;
    FIELD(uint8_t, sub, 0x7c) = b;
    FIELD(uint32_t, sub, 0x80) = 0;
    FIELD(uint32_t, sub, 0x84) = 0;
    FIELD(uint32_t, sub, 0x88) = 0;
    FIELD(uint32_t, sub, 0x00) = ADDR(Layout_Vtable);
    FIELD(uint32_t, self, 0x00) = ADDR(SpinLabel_Vtable);

    s1 = CALL(String_Construct, frame + 0x2c, STR(0x5ebdf8, "duel/effect/layerfont.txt"), (uint32_t)(frame + 0x12));
    s2 = CALL(String_Construct, frame + 0x1c, STR(0x5eb5e0, "Mege/y/"), (uint32_t)(frame + 0x13));

    CALL(String_Concat, (uint32_t)v, s2, s1);

    fn = GAME_VAR(uint32_t, ADDR(Layout_Vtable));
    CALL_THIS(fn, sub, v[0], v[1], v[2], v[3]);

    CALL(String_Tidy, frame + 0x1c, 1);

    {
        uint32_t p = FIELD(uint32_t, frame, 0x30);
        if (p != 0) {
            uint8_t *q = (uint8_t *)(p - 1);
            uint8_t al = *q;
            if (al == 0 || al == 0xff) {
                CALL(Mem_Free, (uint32_t)q);
            } else {
                *q = (uint8_t)(al - 1);
            }
        }
    }

    return (uint32_t)self;
}
