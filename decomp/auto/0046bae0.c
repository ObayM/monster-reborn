#include "../decomp.h"

static void CopyFontString(uint32_t dst, uint32_t src, uint32_t n) {
    for (uint32_t i = 0; i < n; i++) {
        ((uint8_t *)(uintptr_t)dst)[i] = ((const uint8_t *)(uintptr_t)src)[i];
    }
}

static void BuildFontTemp402850(uint32_t tmp, uint8_t alloc, int use_402960) {
    *(uint8_t *)(uintptr_t)tmp = alloc;
    CALL(String_Tidy, tmp, 0);
    if ((uint8_t)CALL(String_Reserve, tmp, 15, 1) != 0) {
        uint32_t dst = *(uint32_t *)(uintptr_t)(tmp + 4);
        CopyFontString(dst, STR(0x5ec3c8, "deck_c/font.txt"), 15);
        if (use_402960) {
            CALL(String_SetLength, tmp, 15);
        } else {
            *(uint32_t *)(uintptr_t)(tmp + 8) = 15;
            dst = *(uint32_t *)(uintptr_t)(tmp + 4);
            ((uint8_t *)(uintptr_t)dst)[15] = 0;
        }
    }
}

static void BuildFontTempDirect(uint32_t tmp, uint8_t alloc) {
    *(uint8_t *)(uintptr_t)tmp = alloc;
    *(uint32_t *)(uintptr_t)(tmp + 4) = 0;
    *(uint32_t *)(uintptr_t)(tmp + 8) = 0;
    *(uint32_t *)(uintptr_t)(tmp + 12) = 0;
    if ((uint8_t)CALL(String_Reserve, tmp, 15, 1) != 0) {
        uint32_t dst = *(uint32_t *)(uintptr_t)(tmp + 4);
        CopyFontString(dst, STR(0x5ec3c8, "deck_c/font.txt"), 15);
        CALL(String_SetLength, tmp, 15);
    }
}

static void BuildFontTempAssignN(uint32_t tmp, uint8_t alloc) {
    *(uint8_t *)(uintptr_t)tmp = alloc;
    *(uint32_t *)(uintptr_t)(tmp + 4) = 0;
    *(uint32_t *)(uintptr_t)(tmp + 8) = 0;
    *(uint32_t *)(uintptr_t)(tmp + 12) = 0;
    CALL(String_AssignN, tmp, STR(0x5ec3c8, "deck_c/font.txt"), 15);
}

/* constructs the deck screen object and its widgets */
GAME_FN(0x46bae0, THISCALL, uint32_t, TrunkPanel_Construct, (uint32_t self)) {
    uint8_t *base = (uint8_t *)(uintptr_t)self;
    uint32_t tmp[4];
    uint32_t tmp_addr = (uint32_t)(uintptr_t)tmp;
    uint32_t objA[4];
    uint32_t objB[4];
    uint32_t outbuf[4];
    uint8_t alloc12 = ORIG_STACK(uint8_t, 0x12);
    uint8_t alloc13 = ORIG_STACK(uint8_t, 0x13);
    uint32_t old, p, resA, resB, v, ret, vptr, strptr;
    uint32_t strptr_addr, tbladdr, obj22c, t0, t1;
    uint32_t g69c, g698;

    CALL(ScreenObject_Construct, self, 1);
    CALL(TrunkBar_Construct, self + 0x10);

    FIELD(uint32_t, base, 0x100) = 0;
    FIELD(uint32_t, base, 0x104) = 0;
    FIELD(uint8_t, base, 0x108) = 0;
    FIELD(uint32_t, base, 0x10c) = 0xffffffff;
    FIELD(uint32_t, base, 0x110) = 0xfffffffe;
    FIELD(uint32_t, base, 0x114) = 0xffffffff;
    FIELD(uint32_t, base, 0x118) = 1;

    CALL(ImageList_Construct, self + 0x11c);
    FIELD(uint8_t, base, 0x198) = alloc12;
    CALL(String_Tidy, self + 0x198, 0);
    FIELD(uint32_t, base, 0x11c) = ADDR(Layout_Vtable);

    CALL(Surface_Construct, self + 0x1a8);

    CALL(Array_ConstructEach, self + 0x22c, 0xc8, 8, AT_Button_Construct, AT_Button_Destruct);
    CALL(Array_ConstructEach, self + 0x86c, 0xdc, 0xa, AT_TextSprite_Init, AT_TextSprite_Destruct);
    CALL(Array_ConstructEach, self + 0x1104, 0xd8, 0xa, AT_Label_Construct, AT_Label_Destruct);
    CALL(Array_ConstructEach, self + 0x1974, 0xd8, 0xa, AT_Label_Construct, AT_Label_Destruct);
    CALL(Array_ConstructEach, self + 0x21e4, 0xd8, 0xa, AT_Label_Construct, AT_Label_Destruct);
    CALL(Array_ConstructEach, self + 0x2a54, 0xd8, 0xa, AT_Label_Construct, AT_Label_Destruct);
    CALL(Array_ConstructEach, self + 0x32c4, 0xd8, 0xa, AT_Label_Construct, AT_Label_Destruct);

    CALL(ScreenObject_Construct, self + 0x3b34, 1);
    CALL(Surface_Construct, self + 0x3b44);

    FIELD(uint8_t, base, 0x3be0) = 1;
    FIELD(uint32_t, base, 0x3bd0) = 0xffffffff;
    FIELD(uint32_t, base, 0x3bdc) = 0xffffffff;
    FIELD(uint8_t, base, 0x3bf4) = 0;
    FIELD(uint8_t, base, 0x3bf5) = 0;
    FIELD(uint8_t, base, 0x3bf6) = 0;
    FIELD(uint8_t, base, 0x3bf7) = 0;
    FIELD(uint8_t, base, 0x3bf8) = 1;
    FIELD(uint32_t, base, 0x3bfc) = 0;
    FIELD(uint8_t, base, 0x3c01) = 1;
    FIELD(uint8_t, base, 0x3c02) = 0;
    FIELD(uint8_t, base, 0x3c08) = 0;
    FIELD(uint8_t, base, 0x3c09) = 1;
    FIELD(uint32_t, base, 0x3b34) = ADDR(Label_Vtable);
    FIELD(uint32_t, base, 0x3bd8) = 0;
    FIELD(uint32_t, base, 0x3bd4) = 0;
    FIELD(uint32_t, base, 0x3be8) = 0x10000;
    FIELD(uint32_t, base, 0x3be4) = 0x10000;

    old = Label_Users;
    Label_Users = old + 1;
    if (old == 0) {
        p = CALL(Mem_Alloc, 0x8c);
        if (p == 0) {
            Label_Pictures = 0;
        } else {
            CALL(ImageList_Construct, p);
            CALL(Vector_ConstructWithAlloc, p + 0x7c, (uint32_t)(uintptr_t)&alloc12);
            *(uint32_t *)(uintptr_t)p = ADDR(Layout_Vtable);
            Label_Pictures = p;
        }
    }
    v = (uint32_t)Mouse_Object;
    FIELD(uint8_t, base, 0x3c0a) = 0;
    FIELD(uint32_t, base, 0x3c04) = v;

    CALL(ScreenObject_Construct, self + 0x3c0c, 1);
    CALL(Surface_Construct, self + 0x3c1c);

    FIELD(uint8_t, base, 0x3cb8) = 1;
    FIELD(uint32_t, base, 0x3ca8) = 0xffffffff;
    FIELD(uint32_t, base, 0x3cb4) = 0xffffffff;
    FIELD(uint8_t, base, 0x3ccc) = 0;
    FIELD(uint8_t, base, 0x3ccd) = 0;
    FIELD(uint8_t, base, 0x3cce) = 0;
    FIELD(uint8_t, base, 0x3ccf) = 0;
    FIELD(uint8_t, base, 0x3cd0) = 1;
    FIELD(uint32_t, base, 0x3cd4) = 0;
    FIELD(uint8_t, base, 0x3cd9) = 1;
    FIELD(uint8_t, base, 0x3cda) = 0;
    FIELD(uint8_t, base, 0x3ce0) = 0;
    FIELD(uint8_t, base, 0x3ce1) = 1;
    FIELD(uint32_t, base, 0x3c0c) = ADDR(Label_Vtable);
    FIELD(uint32_t, base, 0x3cb0) = 0;
    FIELD(uint32_t, base, 0x3cac) = 0;
    FIELD(uint32_t, base, 0x3cc0) = 0x10000;
    FIELD(uint32_t, base, 0x3cbc) = 0x10000;

    old = Label_Users;
    Label_Users = old + 1;
    if (old == 0) {
        p = CALL(Mem_Alloc, 0x8c);
        if (p == 0) {
            Label_Pictures = 0;
        } else {
            CALL(ImageList_Construct, p);
            CALL(Vector_ConstructWithAlloc, p + 0x7c, (uint32_t)(uintptr_t)&alloc12);
            *(uint32_t *)(uintptr_t)p = ADDR(Layout_Vtable);
            Label_Pictures = p;
        }
    }
    v = (uint32_t)Mouse_Object;
    FIELD(uint8_t, base, 0x3ce2) = 0;
    FIELD(uint32_t, base, 0x3cdc) = v;

    FIELD(uint32_t, base, 0x3ce4) = 0;
    CALL(Array_ConstructEach, self + 0x3ce8, 0xd8, 0xa, AT_Label_Construct, AT_Label_Destruct);
    CALL(Array_ConstructEach, self + 0x4558, 0xd8, 0xa, AT_Label_Construct, AT_Label_Destruct);

    FIELD(uint32_t, base, 0) = ADDR(TrunkPanel_Vtable);
    TrunkPanel_Current = (TrunkPanel *)(self);
    GAME_VAR(uint32_t, ADDR(TrunkPanel_SlideX)) = 0;
    TrunkPanel_ScrollPending = 0;
    TrunkPanel_ListStale = 0;

    resA = CALL(String_Construct, (uint32_t)(uintptr_t)objA, STR(0x5ec3ec, "deck_c/kaban_list.txt"), (uint32_t)(uintptr_t)&alloc12);
    resB = CALL(String_Construct, (uint32_t)(uintptr_t)objB, STR(0x5eb5e0, "Mege/y/"), (uint32_t)(uintptr_t)&alloc13);
    CALL(String_Concat, (uint32_t)(uintptr_t)outbuf, resB, resA);
    vptr = FIELD(uint32_t, base, 0x11c);
    CALL_THIS(*(uint32_t *)(uintptr_t)vptr, self + 0x11c, outbuf[0], outbuf[1], outbuf[2], outbuf[3]);
    CALL(String_Tidy, (uint32_t)(uintptr_t)objB, 1);
    CALL(String_Tidy, (uint32_t)(uintptr_t)objA, 1);

    vptr = FIELD(uint32_t, base, 0x1a8);
    FIELD(uint8_t, base, 4) = 1;
    FIELD(uint32_t, base, 0xc) = 0x7d0;
    CALL_THIS(*(uint32_t *)(uintptr_t)(vptr + 0x68), self + 0x1a8, 0xe6, 0x258, 0);
    CALL(Surface_SetFillColor, self + 0x1a8, 0xff55);
    CALL(Surface_FillRect, self + 0x1a8, 0);
    vptr = FIELD(uint32_t, base, 0x1a8);
    CALL_THIS(*(uint32_t *)(uintptr_t)(vptr + 0x60), self + 0x1a8, 0x55, 0xff, 0);

    FIELD(uint8_t, base, 0x222) = 1;

    strptr_addr = ADDR(TrunkPanel_ButtonFiles);
    tbladdr = ADDR(TrunkPanel_ButtonPositions);
    obj22c = self + 0x22c;
    while (strptr_addr < ADDR(SortPanel_ButtonFiles)) {
        ret = CALL(Mouse_Get);
        strptr = *(uint32_t *)(uintptr_t)strptr_addr;
        CALL(Button_Load, obj22c, strptr, ADDR(InputRef_Vtable), ret, 0, 0);
        t0 = *(uint32_t *)(uintptr_t)tbladdr;
        t1 = *(uint32_t *)(uintptr_t)(tbladdr + 4);
        vptr = *(uint32_t *)(uintptr_t)obj22c;
        CALL_THIS(*(uint32_t *)(uintptr_t)(vptr + 0x10), obj22c, t0, t1);
        FIELD(uint32_t, obj22c, 0xc) = 0x7d1;
        strptr_addr += 4;
        tbladdr += 8;
        obj22c += 0xc8;
    }

    BuildFontTemp402850(tmp_addr, alloc13, 1);
    CALL(Label_LoadLayout, self + 0x3b34, tmp[0], tmp[1], tmp[2], tmp[3]);
    CALL(Label_SetPicture, self + 0x3b34, 0xa, 0x59);
    FIELD(uint32_t, base, 0x3b40) = 0x7d2;
    CALL(Label_SetCell, self + 0x3b34, 0);

    BuildFontTemp402850(tmp_addr, alloc13, 1);
    CALL(Label_LoadLayout, self + 0x3c0c, tmp[0], tmp[1], tmp[2], tmp[3]);
    CALL(Label_SetPicture, self + 0x3c0c, 0xb, 0x16);
    FIELD(uint32_t, base, 0x3c18) = 0x7d1;
    CALL(Label_SetCell, self + 0x3c0c, 0);

    FIELD(uint8_t, base, 0x3ccc) = 1;
    FIELD(uint32_t, base, 0x3cd4) = 7;

    for (uint32_t i = 0; i < 10; i++) {
        uint32_t ks = i * 0x37;
        uint32_t font = self + 0x8ec + i * 0xdc;
        uint32_t ebpbase = self + 0x2288 + i * 0xd8;

        CALL(Font_SetShadowColor, font, 0xffffffff);
        v = CALL(Language_AdjustId, 1);
        CALL(Font_SetFaceByIndex, font, v);
        CALL(Font_SetHeight, font, 0xe);
        CALL(Font_SetWeight, font, 0x2bc);

        BuildFontTemp402850(tmp_addr, alloc13, 0);
        CALL(Label_LoadLayout, ebpbase - 0x1184, tmp[0], tmp[1], tmp[2], tmp[3]);
        CALL(Label_SetPicture, ebpbase - 0x1184, 5, 0);
        *(uint8_t *)(uintptr_t)(ebpbase - 0x1180) = 0;

        BuildFontTemp402850(tmp_addr, alloc13, 0);
        CALL(Label_LoadLayout, ebpbase - 0x914, tmp[0], tmp[1], tmp[2], tmp[3]);
        *(uint8_t *)(uintptr_t)(ebpbase - 0x910) = 0;
        CALL(Label_SetPicture, ebpbase - 0x914, 5, 0);

        BuildFontTemp402850(tmp_addr, alloc13, 0);
        CALL(Label_LoadLayout, ebpbase - 0xa4, tmp[0], tmp[1], tmp[2], tmp[3]);
        CALL(Label_SetPicture, ebpbase - 0xa4, 7, 0x10);
        *(uint8_t *)(uintptr_t)(ebpbase - 0xa0) = 0;

        g69c = GAME_VAR(uint32_t, 0x5db69c);
        g698 = GAME_VAR(uint32_t, 0x5db698);
        *(uint32_t *)(uintptr_t)(ebpbase - 4) = g698 + 0x68;
        *(uint32_t *)(uintptr_t)(ebpbase) = ks + g69c + 0x1b;

        BuildFontTempAssignN(tmp_addr, alloc13);
        CALL(Label_LoadLayout, ebpbase + 0x7cc, tmp[0], tmp[1], tmp[2], tmp[3]);
        CALL(Label_SetPicture, ebpbase + 0x7cc, 8, 0x10);
        *(uint8_t *)(uintptr_t)(ebpbase + 0x7d0) = 0;

        g69c = GAME_VAR(uint32_t, 0x5db69c);
        g698 = GAME_VAR(uint32_t, 0x5db698);
        *(uint32_t *)(uintptr_t)(ebpbase + 0x86c) = g698 + 0x78;
        *(uint32_t *)(uintptr_t)(ebpbase + 0x870) = ks + g69c + 0x1b;

        BuildFontTempAssignN(tmp_addr, alloc13);
        CALL(Label_LoadLayout, ebpbase + 0x103c, tmp[0], tmp[1], tmp[2], tmp[3]);
        CALL(Label_SetPicture, ebpbase + 0x103c, 6, 0xb);
        *(uint8_t *)(uintptr_t)(ebpbase + 0x1040) = 0;

        g69c = GAME_VAR(uint32_t, 0x5db69c);
        g698 = GAME_VAR(uint32_t, 0x5db698);
        *(uint32_t *)(uintptr_t)(ebpbase + 0x10dc) = g698 + 0xa0;
        *(uint32_t *)(uintptr_t)(ebpbase + 0x10e0) = ks + g69c + 0x1f;
    }

    BuildFontTempDirect(tmp_addr, alloc13);
    CALL(Label_LoadLayout, self + 0x3ce8, tmp[0], tmp[1], tmp[2], tmp[3]);

    BuildFontTempDirect(tmp_addr, alloc13);
    CALL(Label_LoadLayout, self + 0x4558, tmp[0], tmp[1], tmp[2], tmp[3]);

    for (uint32_t i = 0; i < 10; i++) {
        uint32_t obj = self + 0x3ce8 + i * 0xd8;
        uint32_t obj2 = self + 0x4558 + i * 0xd8;

        CALL(Label_SetPicture, obj, 2, 0);
        *(uint8_t *)(uintptr_t)(obj + 4) = 1;
        *(uint32_t *)(uintptr_t)(obj + 0xc) = 0x7e4;
        CALL(TrunkPanel_SetCount, self, i, 0x63);

        CALL(Label_SetPicture, obj2, 0xe, 0x10);
        *(uint8_t *)(uintptr_t)(obj2 + 4) = 1;
        *(uint32_t *)(uintptr_t)(obj2 + 0xc) = 0x7e4;
        CALL(Label_SetCell, obj2, 1);
    }

    return self;
}
