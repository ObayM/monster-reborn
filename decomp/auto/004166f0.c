#include "../decomp.h"

/* constructor: initializes base/sub-objects, builds a combined string, and passes it to the sub-object's virtual slot 0 */
GAME_FN(0x4166f0, THISCALL, uint32_t, BustUpReaction_Construct, (uint8_t *self, uint32_t a1, uint32_t a2, uint32_t a3)) {
    uint32_t s1[4], s2[4], byval[4];
    uint8_t *sub = self + 0x20;
    uint32_t ra, rb;
    uint8_t *g;

    CALL(ScreenObject_Construct, self, (uint32_t)(((uint8_t)a3 != 0) + 1));

    FIELD(uint32_t, self, 0x14) = a2;
    FIELD(uint32_t, self, 0x10) = 0;
    FIELD(uint32_t, self, 0x18) = 0;
    FIELD(uint8_t, self, 0x1c) = (uint8_t)a3;
    a3 = (uint32_t)sub;

    CALL(ImageList_ConstructBase, sub);
    CALL(Vector_Construct, sub + 0x5c);

    FIELD(uint32_t, sub, 0) = ADDR(ImageList_Vtable);
    FIELD(uint8_t, sub, 0x6c) = 0;
    FIELD(uint32_t, sub, 0x78) = 0;
    FIELD(uint32_t, sub, 0x74) = 0;
    FIELD(uint32_t, sub, 0x70) = 0;
    FIELD(uint8_t, sub, 0x7c) = (uint8_t)a3;
    CALL(String_Tidy, sub + 0x7c, 0);

    FIELD(uint32_t, sub, 0) = ADDR(Layout_Vtable);
    FIELD(uint32_t, self, 0xb0) = 0;
    FIELD(uint32_t, self, 0xac) = ADDR(BustUpPictureRef_Vtable);
    FIELD(uint32_t, self, 0xb8) = 0;
    FIELD(uint32_t, self, 0xb4) = 0;
    FIELD(uint32_t, self, 0) = ADDR(BustUpReaction_Vtable);

    ra = CALL(String_Construct, s1, a1, &a3);
    rb = CALL(String_Construct, s2, STR(0x5eb5e0, "Mege/y/"), &a2);
    CALL(String_Concat, byval, rb, ra);
    CALL_THIS(*(uint32_t *)(uintptr_t)FIELD(uint32_t, sub, 0), sub, byval[0], byval[1], byval[2], byval[3]);

    CALL(String_Tidy, s2, 1);
    CALL(String_Tidy, s1, 1);

    uint8_t flag = FIELD(uint8_t, self, 0x1c);
    FIELD(uint32_t, self, 0x0c) = 0xf01;
    if (flag != 0) {
        g = (uint8_t *)DuelTransition_Instance;
        if (g != 0 && FIELD(uint8_t, g, 4) == 0) {
            FIELD(uint8_t, g, 5) = 1;
            g = (uint8_t *)DuelTransition_Instance;
            FIELD(uint32_t, g, 8) = 3;
            g = (uint8_t *)DuelTransition_Instance;
            FIELD(uint32_t, g, 0x10) = 0x20;
        }
    }
    return (uint32_t)self;
}
