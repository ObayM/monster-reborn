#include "../decomp.h"

/* constructor for a detail-list UI object: builds sub-objects, loads list/list_detail.txt, and initializes layout fields */
GAME_FN(0x47cbe0, THISCALL, uint32_t, sub_47cbe0, (uint32_t this_)) {
    uint8_t d1 = ORIG_STACK(uint8_t, 0x12);
    uint8_t d2 = ORIG_STACK(uint8_t, 0x13);
    uint32_t tmp1[4], tmp2[4], tmp3[4];
    uint32_t a, b, edi, ebp, vt;
    int32_t v, w;

    CALL(CardList_Init_41a800, this_);
    edi = this_ + 0x1e0;
    CALL(Ctor_413890, edi);
    FIELD(uint8_t, edi, 0x7c) = d1;
    CALL(RefString_Release, edi + 0x7c, 0);
    FIELD(uint32_t, edi, 0) = 0x5da45c;
    ebp = this_ + 0x26c;
    CALL(sub_41c1e0, ebp);
    CALL(sub_41ae80, ebp + 0x64);
    FIELD(uint32_t, ebp, 0) = 0x5dbadc;
    FIELD(uint32_t, this_, 0) = 0x5dbab4;
    a = CALL(String_Construct, (uint32_t)tmp1, (uint32_t)STR(0x5ec6e0, "list/list_detail.txt"), (uint32_t)&d1);
    b = CALL(String_Construct, (uint32_t)tmp2, (uint32_t)STR(0x5eb5e0, "Mege/y/"), (uint32_t)&d2);
    CALL(StrCopyAppend_40eed0, (uint32_t)tmp3, b, a);
    vt = FIELD(uint32_t, edi, 0);
    CALL_THIS(FIELD(uint32_t, vt, 0), edi, tmp3[0], tmp3[1], tmp3[2], tmp3[3]);
    CALL(RefString_Release, (uint32_t)tmp2, 1);
    CALL(RefString_Release, (uint32_t)tmp1, 1);
    vt = FIELD(uint32_t, edi, 0);
    CALL_THIS(FIELD(uint32_t, vt, 8), edi, 0, 0xffffffff);
    CALL(sub_417f40, GAME_VAR(uint32_t, 0x5f2ff8), 0);
    CALL(sub_47d360, ebp, FIELD(uint32_t, FIELD(uint32_t, this_, 0x1e8), 0x20));
    v = FIELD(int32_t, FIELD(uint32_t, this_, 0x1e8), 0x24);
    vt = FIELD(uint32_t, ebp, 0);
    CALL_THIS(FIELD(uint32_t, vt, 4), ebp, (uint32_t)(v / 1000), (uint32_t)(v % 1000));
    FIELD(uint32_t, this_, 0x1dc) = ebp;
    v = FIELD(int32_t, FIELD(uint32_t, this_, 0x1e8), 0xc);
    w = FIELD(int32_t, FIELD(uint32_t, this_, 0x1e8), 0x14);
    FIELD(uint32_t, this_, 0x1cc) = 0xeaff;
    FIELD(uint32_t, this_, 0x1d0) = 0xc5;
    FIELD(uint32_t, this_, 0x1d4) = 0xffffff;
    FIELD(uint32_t, this_, 0x1d8) = 0x5f3e5a;
    FIELD(int32_t, this_, 0x1bc) = v / 1000 + 3;
    FIELD(int32_t, this_, 0x1c0) = v % 1000 + 1;
    FIELD(int32_t, this_, 0x1c4) = w / 1000 - 5;
    FIELD(int32_t, this_, 0x1c8) = w % 1000;
    return this_;
}
