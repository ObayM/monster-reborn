#include "../decomp.h"

/* constructor: sets up base, embedded sub-object at +0x14, vtables, global flag, then loads duelstart effect via virtual call */
GAME_FN(0x4516a0, THISCALL, uint32_t, DuelStartEffect_Construct, (uint8_t *self)) {
    uint8_t *sub = self + 0x14;
    uint8_t dummy1 = 0;
    uint8_t dummy2 = 0;
    uint32_t tmp[4];
    uint32_t buf[8]; /* buf[0..3] = B, buf[4..7] = A */
    uint32_t a, b;
    uint32_t vt;
    uint8_t *g;
    uint8_t *p;
    uint8_t c;

    CALL(ScreenObject_Construct, self, 2);
    FIELD(uint32_t, self, 0x10) = 0;
    CALL(AssetList_Construct, sub);
    FIELD(uint32_t, sub, 0) = ADDR(ImageList_BaseVtable);
    CALL(Vector_Construct, sub + 0x5c);
    FIELD(uint32_t, sub, 0) = ADDR(ImageList_Vtable);
    FIELD(uint8_t, sub, 0x6c) = 0;
    FIELD(uint32_t, sub, 0x78) = 0;
    FIELD(uint32_t, sub, 0x74) = 0;
    FIELD(uint32_t, sub, 0x70) = 0;
    FIELD(uint8_t, sub, 0x7c) = dummy1;
    CALL(String_Tidy, sub + 0x7c, 0);
    FIELD(uint32_t, sub, 0) = ADDR(Layout_Vtable);
    FIELD(uint32_t, self, 0) = ADDR(DuelStartEffect_Vtable);

    g = (uint8_t *)DuelTransition_Instance;
    if (g != 0 && FIELD(uint8_t, g, 4) == 0) {
        FIELD(uint8_t, g, 5) = 1;
        FIELD(uint32_t, (uint8_t *)DuelTransition_Instance, 8) = 0;
        FIELD(uint32_t, (uint8_t *)DuelTransition_Instance, 0x10) = 0x20;
    }

    a = CALL(String_Construct, &buf[4], (const char *)STR(0x5ebd64, "duel/effect/duelstart.txt"), &dummy1);
    b = CALL(String_Construct, &buf[0], (const char *)STR(0x5eb5e0, "Mege/y/"), &dummy2);
    CALL(String_Concat, tmp, b, a);

    vt = FIELD(uint32_t, sub, 0);
    CALL_THIS(FIELD(uint32_t, (uint8_t *)vt, 0), sub, tmp[0], tmp[1], tmp[2], tmp[3]);

    p = (uint8_t *)buf[1];
    if (p != 0) {
        c = p[-1];
        if (c == 0 || c == 0xff) {
            CALL(Mem_Free, p - 1);
        } else {
            p[-1] = (uint8_t)(c - 1);
        }
    }
    buf[1] = 0;
    buf[2] = 0;
    buf[3] = 0;

    p = (uint8_t *)buf[5];
    if (p != 0) {
        c = p[-1];
        if (c == 0 || c == 0xff) {
            CALL(Mem_Free, p - 1);
        } else {
            p[-1] = (uint8_t)(c - 1);
        }
    }
    return (uint32_t)self;
}
