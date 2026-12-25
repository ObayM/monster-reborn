#include "../decomp.h"

/* The counter of cards moved between deck and side deck. */
GAME_FN(0x476560, THISCALL, uint8_t *, SideBalance_Construct, (uint8_t *self)) {
    uint32_t stackframe[14];
    uint32_t tmp[4];
    uint8_t *frame = (uint8_t *)stackframe;
    uint32_t r, s1, s2, v, obj, val14, val18, len, alloc, old, pos;
    uint8_t b;

    frame[2] = ORIG_STACK(uint8_t, 0x12);
    frame[3] = ORIG_STACK(uint8_t, 0x13);

    FIELD(uint32_t, frame, 0x10) = (uint32_t)self;
    CALL(ScreenObject_Construct, self, 1);

    FIELD(uint32_t, frame, 0x0c) = (uint32_t)(self + 0x10);
    CALL(ImageList_Construct, self + 0x10);

    b = ORIG_STACK(uint8_t, 0x12);
    FIELD(uint8_t, self, 0x8c) = b;
    CALL(String_Tidy, self + 0x8c, 0);

    FIELD(uint32_t, self, 0x10) = ADDR(Layout_Vtable);
    FIELD(uint32_t, self, 0x9c) = 0;
    FIELD(uint32_t, self, 0xa0) = 0;
    FIELD(uint32_t, self, 0xa4) = 0x100;
    CALL(Array_ConstructEach, self + 0xa8, 0x80, 3, AT_Surface_Construct, AT_Surface_Destruct);

    FIELD(uint32_t, self, 0x228) = 0;
    FIELD(uint32_t, self, 0x22c) = 1;
    FIELD(uint32_t, frame, 0x0c) = (uint32_t)(self + 0x230);
    CALL(ScreenObject_Construct, self + 0x230, 1);

    CALL(Surface_Construct, self + 0x240);

    FIELD(uint8_t, self, 0x2dc) = 1;
    FIELD(uint32_t, self, 0x2cc) = 0xffffffff;
    FIELD(uint32_t, self, 0x2d8) = 0xffffffff;
    FIELD(uint8_t, self, 0x2f0) = 0;
    FIELD(uint8_t, self, 0x2f1) = 0;
    FIELD(uint8_t, self, 0x2f2) = 0;
    FIELD(uint8_t, self, 0x2f3) = 0;
    FIELD(uint8_t, self, 0x2f4) = 1;
    FIELD(uint32_t, self, 0x2f8) = 0;
    FIELD(uint8_t, self, 0x2fd) = 1;
    FIELD(uint8_t, self, 0x2fe) = 0;
    FIELD(uint8_t, self, 0x304) = 0;
    FIELD(uint8_t, self, 0x305) = 1;
    FIELD(uint32_t, self, 0x230) = ADDR(Label_Vtable);
    FIELD(uint32_t, self, 0x2d4) = 0;
    FIELD(uint32_t, self, 0x2d0) = 0;
    FIELD(uint32_t, self, 0x2e4) = 0x10000;
    FIELD(uint32_t, self, 0x2e0) = 0x10000;

    old = Label_Users;
    Label_Users = old + 1;
    if (old == 0) {
        alloc = CALL(Mem_Alloc, 0x8c);
        FIELD(uint32_t, frame, 0x14) = alloc;
        if (alloc != 0) {
            r = CALL(Layout_Construct, (uint8_t *)alloc);
        } else {
            r = 0;
        }
        Label_Pictures = r;
    }

    v = (uint32_t)Mouse_Object;
    FIELD(uint8_t, self, 0x306) = 0;
    FIELD(uint32_t, self, 0x300) = v;

    FIELD(uint32_t, frame, 0x14) = (uint32_t)(self + 0x308);
    CALL(ScreenObject_Construct, self + 0x308, 1);

    CALL(Surface_Construct, self + 0x318);

    FIELD(uint8_t, self, 0x3b4) = 1;
    FIELD(uint32_t, self, 0x3a4) = 0xffffffff;
    FIELD(uint32_t, self, 0x3b0) = 0xffffffff;
    FIELD(uint8_t, self, 0x3c8) = 0;
    FIELD(uint8_t, self, 0x3c9) = 0;
    FIELD(uint8_t, self, 0x3ca) = 0;
    FIELD(uint8_t, self, 0x3cb) = 0;
    FIELD(uint8_t, self, 0x3cc) = 1;
    FIELD(uint32_t, self, 0x3d0) = 0;
    FIELD(uint8_t, self, 0x3d5) = 1;
    FIELD(uint8_t, self, 0x3d6) = 0;
    FIELD(uint8_t, self, 0x3dc) = 0;
    FIELD(uint8_t, self, 0x3dd) = 1;
    FIELD(uint32_t, self, 0x308) = ADDR(Label_Vtable);
    FIELD(uint32_t, self, 0x3ac) = 0;
    FIELD(uint32_t, self, 0x3a8) = 0;
    FIELD(uint32_t, self, 0x3bc) = 0x10000;
    FIELD(uint32_t, self, 0x3b8) = 0x10000;

    old = Label_Users;
    Label_Users = old + 1;
    if (old == 0) {
        alloc = CALL(Mem_Alloc, 0x8c);
        FIELD(uint32_t, frame, 0x0c) = alloc;
        if (alloc != 0) {
            r = CALL(Layout_Construct, (uint8_t *)alloc);
        } else {
            r = 0;
        }
        Label_Pictures = r;
    }

    v = (uint32_t)Mouse_Object;
    FIELD(uint8_t, self, 0x3de) = 0;
    FIELD(uint32_t, self, 0x3d8) = v;

    FIELD(uint32_t, self, 0x3f0) = 0;
    FIELD(uint32_t, self, 0x3f4) = 0;
    FIELD(uint32_t, self, 0x0) = ADDR(SideBalance_Vtable);

    s1 = CALL(String_Construct, frame + 0x28, (const uint8_t *)STR(0x5ec478, "deck_c/kaban_swap.txt"), frame + 2);
    s2 = CALL(String_Construct, frame + 0x18, (const uint8_t *)STR(0x5eb5e0, "Mege/y/"), frame + 3);

    FIELD(uint32_t, frame, 0x14) = (uint32_t)tmp;
    CALL(String_Concat, tmp, s2, s1);

    v = FIELD(uint32_t, self, 0x10);
    CALL_THIS(FIELD(uint32_t, (uint8_t *)v, 0), self + 0x10, tmp[0], tmp[1], tmp[2], tmp[3]);

    CALL(String_Tidy, frame + 0x18, 1);
    CALL(String_Tidy, frame + 0x28, 1);

    obj = CALL(ImageList_Get, self + 0x10, 3);
    v = FIELD(uint32_t, (uint8_t *)obj, 0);
    CALL_THIS(FIELD(uint32_t, (uint8_t *)v, 0x38), (uint8_t *)obj, frame + 4, frame + 8);

    val18 = FIELD(uint32_t, frame, 0x08);
    val14 = FIELD(uint32_t, frame, 0x04);
    v = FIELD(uint32_t, self, 0xa8);
    CALL_THIS(FIELD(uint32_t, (uint8_t *)v, 0x68), self + 0xa8, val14, val18, 0);

    val18 = FIELD(uint32_t, frame, 0x08);
    val14 = FIELD(uint32_t, frame, 0x04);
    v = FIELD(uint32_t, self, 0x128);
    CALL_THIS(FIELD(uint32_t, (uint8_t *)v, 0x68), self + 0x128, val14, val18, 0);

    val18 = FIELD(uint32_t, frame, 0x08);
    val14 = FIELD(uint32_t, frame, 0x04);
    v = FIELD(uint32_t, self, 0x1a8);
    CALL_THIS(FIELD(uint32_t, (uint8_t *)v, 0x68), self + 0x1a8, val14, val18, 0);

    CALL(SideBalance_SetPanel, self, 0, 3);

    b = frame[3];
    FIELD(uint32_t, frame, 0x14) = (uint32_t)tmp;
    FIELD(uint32_t, frame, 0x0c) = (uint32_t)tmp;
    ((uint8_t *)tmp)[0] = b;
    CALL(String_Tidy, tmp, 0);

    len = 0;
    while (*(const uint8_t *)(0x5ec3c8u + len) != 0) {
        len++;
    }
    CALL(String_AssignN, tmp, (const uint8_t *)STR(0x5ec3c8, "deck_c/font.txt"), len);
    CALL(Label_LoadLayout, self + 0x230, tmp[0], tmp[1], tmp[2], tmp[3]);

    val14 = FIELD(uint32_t, frame, 0x04);
    pos = 0x320u - val14;
    FIELD(uint32_t, self, 0x2d0) = pos;
    FIELD(uint32_t, self, 0x2d4) = 0xd2;
    CALL(Label_SetPicture, self + 0x230, 0x0c, 0x1a);

    b = frame[3];
    FIELD(uint8_t, self, 0x306) = 1;
    FIELD(uint8_t, self, 0x234) = 0;
    FIELD(uint32_t, frame, 0x14) = (uint32_t)tmp;
    ((uint8_t *)tmp)[0] = b;
    CALL(String_Tidy, tmp, 0);

    len = 0;
    while (*(const uint8_t *)(0x5ec3c8u + len) != 0) {
        len++;
    }
    CALL(String_AssignN, tmp, (const uint8_t *)STR(0x5ec3c8, "deck_c/font.txt"), len);
    CALL(Label_LoadLayout, self + 0x308, tmp[0], tmp[1], tmp[2], tmp[3]);

    val14 = FIELD(uint32_t, frame, 0x04);
    FIELD(uint32_t, self, 0x3ac) = 0xd2;
    pos = 0x320u - val14;
    FIELD(uint32_t, self, 0x3a8) = pos;
    FIELD(uint8_t, self, 0x30c) = 0;

    return self;
}
