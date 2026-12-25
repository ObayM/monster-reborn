#include "../decomp.h"

/* constructs the main object and its embedded container, then initializes a global mode */
GAME_FN(0x417a50, THISCALL, uint32_t, TrialPanel_Construct, (void *self_))
{
    uint32_t byval[4];
    uint8_t *self = (uint8_t *)self_;
    uint8_t *frame = (uint8_t *)guest_frame();
    uint8_t *tmp = (uint8_t *)byval;
    uint8_t *sub;
    uint8_t *titleRet;
    uint8_t *megeRet;
    uint8_t *vt;
    uint32_t fn;
    uint32_t a0, a1, a2, a3;
    int32_t n;
    int32_t i;
    uint8_t *gp;

    FIELD(uint32_t, frame, 0x14) = (uint32_t)(uintptr_t)self;
    CALL(ScreenObject_Construct, self, 2);

    sub = self + 0x14;
    FIELD(uint32_t, self, 0x10) = 0;
    FIELD(uint32_t, frame, 0x18) = (uint32_t)(uintptr_t)sub;

    CALL(AssetList_Construct, sub);
    FIELD(uint32_t, sub, 0) = ADDR(ImageList_BaseVtable);

    CALL(Vector_Construct, sub + 0x5c);
    FIELD(uint32_t, sub, 0) = ADDR(ImageList_Vtable);
    FIELD(uint8_t, sub, 0x6c) = 0;
    FIELD(uint32_t, sub, 0x78) = 0;
    FIELD(uint32_t, sub, 0x74) = 0;
    FIELD(uint32_t, sub, 0x70) = 0;

    FIELD(uint8_t, sub, 0x7c) = FIELD(uint8_t, frame, 0x12);
    CALL(String_Tidy, sub + 0x7c, 0);
    FIELD(uint32_t, sub, 0) = ADDR(Layout_Vtable);

    FIELD(uint32_t, self, 0) = ADDR(TrialPanel_Vtable);
    titleRet = (uint8_t *)CALL(String_Construct, frame + 0x2c, (const char *)STR(0x5eb860, "title/trial.txt"), frame + 0x12);
    megeRet = (uint8_t *)CALL(String_Construct, frame + 0x1c, (const char *)STR(0x5eb5e0, "Mege/y/"), frame + 0x13);

    FIELD(uint32_t, frame, 0x18) = (uint32_t)(uintptr_t)tmp;
    CALL(String_Concat, tmp, megeRet, titleRet);

    vt = (uint8_t *)FIELD(uint32_t, sub, 0);
    fn = FIELD(uint32_t, vt, 0);
    a0 = FIELD(uint32_t, tmp, 0);
    a1 = FIELD(uint32_t, tmp, 4);
    a2 = FIELD(uint32_t, tmp, 8);
    a3 = FIELD(uint32_t, tmp, 12);
    CALL_THIS(fn, sub, a0, a1, a2, a3);

    CALL(String_Tidy, frame + 0x1c, 1);
    CALL(String_Tidy, frame + 0x2c, 1);

    vt = (uint8_t *)FIELD(uint32_t, sub, 0);
    fn = FIELD(uint32_t, vt, 0x24);
    n = (int32_t)CALL_THIS(fn, sub);
    if (n > 0) {
        i = 0;
        do {
            vt = (uint8_t *)FIELD(uint32_t, sub, 0);
            fn = FIELD(uint32_t, vt, 0x08);
            CALL_THIS(fn, sub, i, 0xffffffffu);

            vt = (uint8_t *)FIELD(uint32_t, sub, 0);
            fn = FIELD(uint32_t, vt, 0x24);
            i = i + 1;
            n = (int32_t)CALL_THIS(fn, sub);
        } while (i < n);
    }

    gp = (uint8_t *)DuelTransition_Instance;
    if (gp != 0 && FIELD(uint8_t, gp, 4) == 0) {
        FIELD(uint8_t, gp, 5) = 1;
        gp = (uint8_t *)DuelTransition_Instance;
        FIELD(uint32_t, gp, 0x08) = 3;
        gp = (uint8_t *)DuelTransition_Instance;
        FIELD(uint32_t, gp, 0x10) = 0x20;
    }

    return (uint32_t)(uintptr_t)self;
}
