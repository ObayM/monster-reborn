#include "../decomp.h"

/* builds a path string from the argument, assigns it to this, then invokes the finalizer */
static void ReleaseRef(uint32_t ptr) {
    if (ptr != 0) {
        uint8_t *base = (uint8_t *)(ptr - 1);
        uint8_t ref = *base;
        if (ref == 0 || ref == 0xff) {
            CALL(Mem_Free, base);
        } else {
            *base = (uint8_t)(ref - 1);
        }
    }
}

GAME_FN(0x5445c0, THISCALL, uint32_t, WindowFinder_ActivateByExePath, (uint32_t self, uint32_t param)) {
    uint8_t obj1[16];
    uint8_t obj2[16];
    uint32_t len;
    uint32_t ret;
    uint32_t path;
    uint32_t data1;

    if (CALL(WindowFinder_LoadToolhelp, self) != 0)
        return 1;

    FIELD(uint8_t, obj1, 0) = (uint8_t)param;

    len = 0;
    {
        const uint8_t *s = (const uint8_t *)param;
        while (s[len] != 0)
            len++;
    }

    FIELD(uint32_t, obj1, 4) = 0;
    FIELD(uint32_t, obj1, 8) = 0;
    FIELD(uint32_t, obj1, 0xc) = 0;

    ret = CALL(String_Reserve, obj1, len, 1);
    if ((uint8_t)ret != 0) {
        uint8_t *dst = (uint8_t *)FIELD(uint32_t, obj1, 4);
        const uint8_t *src = (const uint8_t *)param;
        uint32_t i;
        for (i = 0; i < len; i++)
            dst[i] = src[i];

        CALL(String_SetLength, obj1, len);
    }

    path = CALL(Path_StripDir, obj2, obj1);
    CALL(String_AssignSub, self, path, 0, String_NoPosition);

    ReleaseRef(FIELD(uint32_t, obj2, 4));
    data1 = FIELD(uint32_t, obj1, 4);

    FIELD(uint32_t, obj2, 4) = 0;
    FIELD(uint32_t, obj2, 8) = 0;
    FIELD(uint32_t, obj2, 0xc) = 0;

    ReleaseRef(data1);

    FIELD(uint32_t, obj1, 4) = 0;
    FIELD(uint32_t, obj1, 8) = 0;
    FIELD(uint32_t, obj1, 0xc) = 0;

    return CALL(WindowFinder_EnumWindows, self);
}
