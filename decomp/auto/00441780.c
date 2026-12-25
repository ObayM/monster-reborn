#include "../decomp.h"

/* constructor for the ritual dialog object, initializing base classes, subobjects and strings */
GAME_FN(0x441780, THISCALL, uint32_t, RitualDialog_Construct,
        (uint8_t *self, uint32_t arg1, uint32_t arg2))
{
    uint32_t byval[4];
    uint8_t *gf;
    uint8_t *sub;
    uint8_t *ref;
    uint32_t ret1, ret2;
    uint32_t vtbl, vfn;
    uint32_t local[4];
    uint32_t p;
    uint32_t a1, a2;
    uint8_t c;
    int32_t x, half;

    gf = (uint8_t *)guest_frame();

    FIELD(uint32_t, gf, 0x10) = (uint32_t)self;
    CALL(ScreenObject_Construct, self, 1);

    FIELD(uint32_t, self, 0x00) = ADDR(Popup_Vtable);
    FIELD(uint32_t, self, 0x10) = 0;
    FIELD(uint8_t, self, 0x18) = 0;
    FIELD(uint8_t, self, 0x19) = 0;
    FIELD(uint32_t, self, 0x0c) = 0x700;
    FIELD(uint32_t, self, 0x14) = 0x100;

    FIELD(uint8_t, self, 0x34) = (uint8_t)arg1;
    CALL(String_Tidy, self + 0x34, 0);

    CALL(TextStyle_ConstructHolder, self + 0x48);
    CALL(Layout_Construct, self + 0x5c);

    FIELD(uint32_t, self, 0x00) = ADDR(Dialog_Vtable);
    CALL(Dialog_LoadText, self, arg1, 0);

    sub = self + 0xe8;
    FIELD(uint32_t, gf, 0x48) = (uint32_t)sub;
    CALL(AssetList_Construct, sub);

    FIELD(uint32_t, sub, 0x00) = ADDR(ImageList_BaseVtable);
    CALL(Vector_Construct, sub + 0x5c);

    FIELD(uint32_t, sub, 0x00) = ADDR(ImageList_Vtable);
    FIELD(uint8_t, sub, 0x6c) = 0;
    FIELD(uint32_t, sub, 0x78) = 0;
    FIELD(uint32_t, sub, 0x74) = 0;
    FIELD(uint32_t, sub, 0x70) = 0;
    FIELD(uint8_t, sub, 0x7c) = (uint8_t)(uint32_t)sub;
    CALL(String_Tidy, sub + 0x7c, 0);
    FIELD(uint32_t, sub, 0x00) = ADDR(Layout_Vtable);

    FIELD(uint32_t, self, 0x00) = ADDR(RitualDialog_Vtable);
    FIELD(uint32_t, self, 0x174) = arg2;

    ret1 = CALL(String_Construct, gf + 0x28, (const char *)STR(0x5eba84, "duel/dialog/ritualdlg.txt"), gf + 0x48);
    ret2 = CALL(String_Construct, gf + 0x18, (const char *)STR(0x5eb5e0, "Mege/y/"), gf + 0x4c);

    local[0] = FIELD(uint32_t, (uint8_t *)byval, 0);
    local[1] = FIELD(uint32_t, (uint8_t *)byval, 4);
    local[2] = FIELD(uint32_t, (uint8_t *)byval, 8);
    local[3] = FIELD(uint32_t, (uint8_t *)byval, 12);
    FIELD(uint32_t, gf, 0x14) = (uint32_t)((uint8_t *)byval);
    CALL(String_Concat, (uint32_t)local, ret2, ret1);

    vtbl = FIELD(uint32_t, sub, 0);
    vfn = FIELD(uint32_t, (uint8_t *)vtbl, 0);
    CALL_THIS(vfn, sub, local[0], local[1], local[2], local[3]);

    CALL(String_Tidy, gf + 0x18, 1);

    p = FIELD(uint32_t, gf, 0x2c);
    if (p != 0) {
        ref = (uint8_t *)(p - 1);
        c = FIELD(uint8_t, ref, 0);
        if (c == 0 || c == 0xff) {
            CALL(Mem_Free, ref);
        } else {
            FIELD(uint8_t, ref, 0) = (uint8_t)(c - 1);
        }
    }

    a1 = FIELD(uint32_t, self, 0x2c);
    a2 = FIELD(uint32_t, self, 0x30) + 0x28;
    CALL(Dialog_FitSize, self, a1, a2);

    x = (int32_t)FIELD(uint32_t, self, 0x30);
    half = x / 2;
    FIELD(uint32_t, self, 0x20) =
        FIELD(uint32_t, self, 0x20) + (uint32_t)(-half);

    return (uint32_t)self;
}
