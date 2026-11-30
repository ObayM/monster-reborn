#include "../decomp.h"

/* locks the DirectDraw surface (retrying while lost), caches pointer/pitch/rect, then unlocks it */
GAME_FN(0x4ac000, THISCALL, uint32_t, sub_4ac000, (uint8_t *self)) {
    uint32_t desc[27];
    uint32_t rect[4];
    uint32_t obj;
    uint32_t r;
    int i;

    obj = CALL_THIS(0x4ac0f0, self);
    FIELD(uint32_t, self, 0x74) = CALL_CDECL(0x4a6120, obj);

    for (i = 1; i < 27; i++) desc[i] = 0;
    desc[0] = 0x6c;

    obj = CALL_THIS(0x4ac0f0, self);
    r = CALL_STD(FIELD(uint32_t, FIELD(uint32_t, obj, 0), 0x64), obj, 0, (uint32_t)(uintptr_t)desc, 0, 0);
    while (r == 0x8876021c) {
        obj = CALL_THIS(0x4ac0f0, self);
        r = CALL_STD(FIELD(uint32_t, FIELD(uint32_t, obj, 0), 0x64), obj, 0, (uint32_t)(uintptr_t)desc, 0, 0);
    }
    if (r != 0) {
        FIELD(uint8_t, self, 0xc) = 0;
        return 1;
    }

    CALL_STD(GAME_VAR(uint32_t, 0x5da2ac), (uint32_t)(uintptr_t)rect, 0, 0,
             FIELD(uint32_t, self, 0x3c), FIELD(uint32_t, self, 0x40));

    FIELD(uint32_t, self, 0x10) = desc[9];
    FIELD(uint32_t, self, 0x14) = desc[4];
    FIELD(uint8_t, self, 0xc) = 1;
    FIELD(uint32_t, self, 0x18) = rect[0];
    FIELD(uint32_t, self, 0x2c) = 0;
    FIELD(uint32_t, self, 0x1c) = rect[1];
    FIELD(uint32_t, self, 0x20) = rect[2];
    FIELD(uint32_t, self, 0x24) = rect[3];

    obj = CALL_THIS(0x4ac0f0, self);
    CALL_STD(FIELD(uint32_t, FIELD(uint32_t, obj, 0), 0x80), obj, 0);
    return 0;
}
