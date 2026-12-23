#include "../decomp.h"

/* initializes several subobjects and their vtables, then releases two globals on the last counter decrement */
GAME_FN(0x485580, THISCALL, void, sub_485580, (uint8_t *self)) {
    uint8_t *p = self;

    CALL_THIS(0x43ffd0, p + 0x61e4);
    FIELD(uint32_t, p, 0x61d4) = 0x5db058;
    CALL_THIS(0x443050, p + 0x61d4);
    FIELD(uint32_t, p, 0x61d4) = 0x5da448;

    FIELD(uint32_t, p, 0x61a4) = 0x5db008;
    CALL_THIS(0x448db0, p + 0x61a4);
    FIELD(uint32_t, p, 0x61a4) = 0x5da448;
    CALL_THIS(0x40ddb0, p + 0x6118);
    CALL_THIS(0x45cfe0, p + 0x6108);

    FIELD(uint32_t, p, 0x60dc) = 0x5db008;
    CALL_THIS(0x448db0, p + 0x60dc);
    FIELD(uint32_t, p, 0x60dc) = 0x5da448;
    CALL_THIS(0x40ddb0, p + 0x6050);
    CALL_THIS(0x45cfe0, p + 0x6040);

    FIELD(uint32_t, p, 0x6014) = 0x5db008;
    CALL_THIS(0x448db0, p + 0x6014);
    FIELD(uint32_t, p, 0x6014) = 0x5da448;
    CALL_THIS(0x40ddb0, p + 0x5f88);
    CALL_THIS(0x45cfe0, p + 0x5f78);

    FIELD(uint32_t, p, 0x5f68) = 0x5dbc78;
    CALL_THIS(0x443050, p + 0x5f68);
    FIELD(uint32_t, p, 0x5f68) = 0x5da448;

    FIELD(uint32_t, p, 0x536c) = 0x5db7ec;
    CALL_THIS(0x43ffd0, p + 0x5f4c);
    CALL_THIS(0x46a930, p + 0x5de8);
    CALL_THIS(0x43ffd0, p + 0x5dd4);
    CALL_THIS(0x477ae0, p + 0x5dc4);
    CALL_THIS(0x448fd0, p + 0x5db4);

    CALL_STD(0x5c3c2d, p + 0x5cd0, 0x18, 9, 0x4941c0);
    CALL_STD(0x5c3c2d, p + 0x5c60, 0x1c, 4, 0x482db0);
    CALL_STD(0x5c3c2d, p + 0x5578, 0xd8, 8, 0x463a40);

    CALL_THIS(0x40ddb0, p + 0x5480);

    CALL_STD(0x5c3c2d, p + 0x541c, 0x10, 4, 0x43ffd0);
    CALL_STD(0x5c3c2d, p + 0x53dc, 0x10, 4, 0x43ffd0);

    CALL_THIS(0x477a00, p + 0x53cc);
    CALL_STD(0x5c3c2d, p + 0x538c, 0x10, 4, 0x43ffd0);

    CALL_THIS(0x4a9db0, p + 0x52dc);
    CALL_THIS(0x4a9db0, p + 0x5254);
    CALL_THIS(0x46c5f0, p + 0x48c);
    CALL_THIS(0x46eb80, p + 0x39c);
    CALL_THIS(0x4a9db0, p + 0x31c);
    CALL_THIS(0x40ddb0, p + 0x290);
    CALL_THIS(0x41b080, p + 0xa0);

    FIELD(uint32_t, p, 0x9c) = 0x5da888;

    {
        uint32_t count = GAME_VAR(uint32_t, 0x5f2ff0) - 1;
        GAME_VAR(uint32_t, 0x5f2ff0) = count;
        if (count == 0) {
            void *obj = (void *)GAME_VAR(uint32_t, 0x5f2ff8);
            if (obj != 0) {
                uint32_t *vt = (uint32_t *)*(uint32_t *)obj;
                CALL_THIS(vt[13], obj, 1);
                GAME_VAR(uint32_t, 0x5f2ff8) = 0;
            }
            obj = (void *)GAME_VAR(uint32_t, 0x5f2ff4);
            if (obj != 0) {
                uint32_t *vt = (uint32_t *)*(uint32_t *)obj;
                CALL_THIS(vt[13], obj, 1);
                GAME_VAR(uint32_t, 0x5f2ff4) = 0;
            }
        }
    }

    CALL_THIS(0x40ddb0, p + 0x10);
    FIELD(uint32_t, p, 0) = 0x5db258;
}
