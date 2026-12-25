#include "../decomp.h"

/* Commits a pending operation: runs vtable checks, updates the sub-objects, and stores the result args */
GAME_FN(0x4a8a70, THISCALL, void, Display_CreateSurfaces, (uint8_t *self, uint32_t a, uint32_t b, uint32_t c, uint32_t d)) {
    uint32_t *obj;
    uint32_t r;
    uint8_t bl;
    uint8_t flag;
    uint8_t *edi;
    uint8_t *ebp;

    if (FIELD(uint8_t, self, 0x1c) == 0) return;
    obj = FIELD(uint32_t *, self, 0x8);
    if (obj == NULL) return;
    bl = (uint8_t)c;
    if (bl == 0) {
        r = CALL_STD(((uint32_t *)*obj)[0x50 / 4], obj, FIELD(uint32_t, self, 0x1b4), 8);
        if (r != 0) return;
    } else {
        r = CALL_STD(((uint32_t *)*obj)[0x50 / 4], obj, FIELD(uint32_t, self, 0x1b4), 0x11);
        if (r != 0) return;
        obj = FIELD(uint32_t *, self, 0x8);
        r = CALL_STD(((uint32_t *)*obj)[0x54 / 4], obj, a, b, d);
        if (r != 0) return;
    }
    {
        uint8_t cur = FIELD(uint8_t, self, 0xc);
        uint8_t v = (cur == bl && cur == 0) ? 0 : 1;
        FIELD(uint8_t, self, 0x1d) = (uint8_t)(FIELD(uint8_t, self, 0x1d) | v);
    }
    edi = self + 0x20;
    FIELD(uint8_t, self, 0xc) = bl;
    *(uint8_t *)&c = 0;
    r = CALL(Surface_CreatePrimary, edi, &c, a, b);
    if (r != 0) return;
    ebp = self + 0x1a0;
    CALL(Clipper_Release, ebp);
    if (bl == 0) {
        r = CALL(Clipper_Attach, ebp, edi, FIELD(uint32_t, self, 0x1b4));
        if (r != 0) return;
    }
    flag = (FIELD(uint32_t, self, 0x94) == 2) ? 1 : 0;
    if (flag) FIELD(uint8_t, self, 0x19d) = 1;
    r = CALL(Surface_CreateBackBuffer, self + 0x120, edi, &c);
    if (r != 0) return;
    if (flag) {
        uint8_t *p = self + 0xa0;
        CALL_THIS(((uint32_t *)FIELD(uint32_t *, self, 0xa0))[0xe0 / 4], p, a, b, 0, 1);
    }
    Window_Fullscreen = bl;
    r = CALL(ThreadTable_GetApp);
    CALL(Window_UpdateMode, r + 0x14);
    FIELD(uint8_t, self, 0x1c) = 0;
    FIELD(uint32_t, self, 0x18) = d;
    FIELD(uint32_t, self, 0x10) = a;
    FIELD(uint32_t, self, 0x14) = b;
}
