#include "../decomp.h"

/* locks the DirectDraw surface (retrying while lost), caches pointer/pitch/rect, then unlocks it */
GAME_FN(0x4ac000, THISCALL, uint32_t, Surface_InitFromDirectDraw, (uint8_t *self)) {
    uint32_t desc[27];
    uint32_t rect[4];
    uint32_t obj;
    uint32_t r;
    int i;

    obj = CALL(Surface_GetDirectDraw, self);
    FIELD(uint32_t, self, 0x74) = CALL(Surface_GetPixelFormatType, obj);

    for (i = 1; i < 27; i++) desc[i] = 0;
    desc[0] = 0x6c;

    obj = CALL(Surface_GetDirectDraw, self);
    r = CALL_STD(FIELD(uint32_t, FIELD(uint32_t, obj, 0), 0x64), obj, 0, (uint32_t)(uintptr_t)desc, 0, 0);
    while (r == 0x8876021c) {
        obj = CALL(Surface_GetDirectDraw, self);
        r = CALL_STD(FIELD(uint32_t, FIELD(uint32_t, obj, 0), 0x64), obj, 0, (uint32_t)(uintptr_t)desc, 0, 0);
    }
    if (r != 0) {
        FIELD(uint8_t, self, 0xc) = 0;
        return 1;
    }

    WIN32(SetRect, (uint32_t)(uintptr_t)rect, 0, 0,
             FIELD(uint32_t, self, 0x3c), FIELD(uint32_t, self, 0x40));

    FIELD(uint32_t, self, 0x10) = desc[9];
    FIELD(uint32_t, self, 0x14) = desc[4];
    FIELD(uint8_t, self, 0xc) = 1;
    FIELD(uint32_t, self, 0x18) = rect[0];
    FIELD(uint32_t, self, 0x2c) = 0;
    FIELD(uint32_t, self, 0x1c) = rect[1];
    FIELD(uint32_t, self, 0x20) = rect[2];
    FIELD(uint32_t, self, 0x24) = rect[3];

    obj = CALL(Surface_GetDirectDraw, self);
    CALL_STD(FIELD(uint32_t, FIELD(uint32_t, obj, 0), 0x80), obj, 0);
    return 0;
}
