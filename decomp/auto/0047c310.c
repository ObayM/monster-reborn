#include "../decomp.h"

static uint32_t load_le32(const uint8_t *p) {
    return (uint32_t)p[0] | ((uint32_t)p[1] << 8) |
           ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24);
}

/* constructor: initializes the object and lazily creates the shared path/font helper */
GAME_FN(0x47c310, THISCALL, uint32_t *, LifeDisplay_Construct, (uint32_t *self)) {
    uint32_t byval[4];
    uint8_t *frame = (uint8_t *)guest_frame();
    uint8_t *alloc1 = frame + 0x11;
    uint8_t *alloc2 = frame + 0x12;
    uint8_t *alloc3 = frame + 0x13;
    uint8_t *s2 = frame + 0x1c;
    uint8_t *s1 = frame + 0x2c;
    uint8_t *tmp = (uint8_t *)byval;
    uint32_t oldcnt, a, b, w0, w1, w2, w3;
    uint32_t *p;

    CALL(ScreenObject_Construct, self, 1);
    self[4] = 0;
    self[5] = ADDR(NumberFont_Vtable);

    oldcnt = NumberFont_Users;
    NumberFont_Users = oldcnt + 1;

    if (oldcnt == 0) {
        p = (uint32_t *)CALL(Mem_Alloc, 0x8c);
        if (p != NULL) {
            CALL(ImageList_ConstructBase, p);
            CALL(Vector_Construct, (uint8_t *)p + 0x5c);

            p[0] = ADDR(ImageList_Vtable);
            *((uint8_t *)p + 0x6c) = 0;
            p[0x1e] = 0;
            p[0x1d] = 0;
            p[0x1c] = 0;

            CALL(Vector_ConstructWithAlloc, (uint8_t *)p + 0x7c, alloc1);
            p[0] = ADDR(Layout_Vtable);
        }
        GAME_VAR(uint32_t *, ADDR(NumberFont_Pictures)) = p;

        a = CALL(String_Construct, s1, (const char *)STR(0x5eb7d4, "duel/font/number.txt"), alloc2);
        b = CALL(String_Construct, s2, (const char *)STR(0x5eb5e0, "Mege/y/"), alloc3);
        CALL(String_Concat, tmp, b, a);

        w0 = load_le32(tmp + 0);
        w1 = load_le32(tmp + 4);
        w2 = load_le32(tmp + 8);
        w3 = load_le32(tmp + 12);

        CALL_THIS(*(uint32_t *)p[0], p, w0, w1, w2, w3);

        CALL(String_Tidy, (uint32_t *)s2, 1);
        CALL(String_Tidy, (uint32_t *)s1, 1);
    }

    self[6] = 0;
    self[7] = 10;
    self[8] = 0;
    self[9] = 8000;
    self[10] = 0;
    self[11] = 0xffffffffu;
    *(uint8_t *)(self + 0xc) = 0;
    self[0xd] = 0x100;
    self[0xe] = 0;
    self[0xf] = 0;
    self[0] = ADDR(LifeDisplay_Vtable);
    self[3] = 0x180;
    return self;
}
