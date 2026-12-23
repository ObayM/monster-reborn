#include "../decomp.h"

/* initializes a large game object, constructing its member subobjects and setting their vtables in order */
GAME_FN(0x485a70, THISCALL, void, sub_485a70, (uint8_t *self)) {
    uint32_t v;
    uint32_t obj;
    uint32_t vt;

    FIELD(uint32_t, self, 0x11e4) = 0x5db008;
    CALL_THIS(0x448db0, self + 0x11e4);
    FIELD(uint32_t, self, 0x11e4) = 0x5da448;

    CALL_THIS(0x402850, self + 0x11d4, 1);
    CALL_THIS(0x40eb30, self + 0x1158);
    CALL_THIS(0x45cfe0, self + 0x1148);

    CALL_THIS(0x43ffd0, self + 0x1134);
    FIELD(uint32_t, self, 0x1124) = 0x5db058;
    CALL_THIS(0x443050, self + 0x1124);
    FIELD(uint32_t, self, 0x1124) = 0x5da448;

    FIELD(uint32_t, self, 0x1114) = 0x5dbc78;
    CALL_THIS(0x443050, self + 0x1114);
    FIELD(uint32_t, self, 0x1114) = 0x5da448;

    FIELD(uint32_t, self, 0x518) = 0x5db7ec;
    CALL_THIS(0x43ffd0, self + 0x10f8);
    CALL_THIS(0x46a930, self + 0xf94);
    CALL_THIS(0x43ffd0, self + 0xf80);

    FIELD(uint32_t, self, 0xf70) = 0x5db7f0;
    CALL_THIS(0x443050, self + 0xf70);
    FIELD(uint32_t, self, 0xf70) = 0x5da448;
    CALL_THIS(0x448fd0, self + 0xf60);

    CALL_STD(0x5c3c2d, (uint32_t)(self + 0xe7c), 0x18, 9, 0x4941c0);
    CALL_STD(0x5c3c2d, (uint32_t)(self + 0xe0c), 0x1c, 4, 0x482db0);
    CALL_STD(0x5c3c2d, (uint32_t)(self + 0x724), 0xd8, 8, 0x463a40);

    CALL_THIS(0x40ddb0, self + 0x62c);
    CALL_STD(0x5c3c2d, (uint32_t)(self + 0x5c8), 0x10, 4, 0x43ffd0);
    CALL_STD(0x5c3c2d, (uint32_t)(self + 0x588), 0x10, 4, 0x43ffd0);
    CALL_THIS(0x477a00, self + 0x578);
    CALL_STD(0x5c3c2d, (uint32_t)(self + 0x538), 0x10, 4, 0x43ffd0);

    CALL_THIS(0x4a9db0, self + 0x48c);

    CALL_THIS(0x40ddb0, self + 0x400);
    CALL_THIS(0x41c2a0, self + 0x39c);
    CALL_THIS(0x4a9db0, self + 0x31c);
    CALL_THIS(0x40ddb0, self + 0x290);
    CALL_THIS(0x41b080, self + 0xa0);

    FIELD(uint32_t, self, 0x9c) = 0x5da888;

    v = GAME_VAR(uint32_t, 0x5f2ff0) - 1;
    GAME_VAR(uint32_t, 0x5f2ff0) = v;
    if (v == 0) {
        obj = GAME_VAR(uint32_t, 0x5f2ff8);
        if (obj != 0) {
            vt = *(uint32_t *)obj;
            CALL_THIS(*(uint32_t *)(vt + 0x34), (void *)obj, 1);
            GAME_VAR(uint32_t, 0x5f2ff8) = 0;
        }
        obj = GAME_VAR(uint32_t, 0x5f2ff4);
        if (obj != 0) {
            vt = *(uint32_t *)obj;
            CALL_THIS(*(uint32_t *)(vt + 0x34), (void *)obj, 1);
            GAME_VAR(uint32_t, 0x5f2ff4) = 0;
        }
    }

    CALL_THIS(0x402850, self + 0x8c, 1);
    CALL_THIS(0x40eb30, self + 0x10);
    FIELD(uint32_t, self, 0x0) = 0x5db258;
}
