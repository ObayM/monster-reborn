#include "../decomp.h"

/* constructor for a duel detail object (derived from CardInfo_Construct base), loads "Mege/y/duel/detail/detail.txt" and sets layout fields */
GAME_FN(0x41be80, THISCALL, uint8_t *, DuelDetail_Construct, (uint8_t *self)) {
    uint8_t *sub = self + 0x1e0;
    uint8_t *sub2 = self + 0x26c;
    uint8_t dummy1 = ORIG_STACK(uint8_t, 0x12);
    uint8_t dummy2 = ORIG_STACK(uint8_t, 0x13);
    uint32_t str1[4];
    uint32_t str2[4];
    uint32_t tmp[4];
    uint32_t idx;
    uint32_t r1;
    uint32_t r2;
    uint32_t *obj;
    uint32_t *arr;
    uint8_t *tbl;

    CALL(CardInfo_Construct, self);
    CALL(ImageList_ConstructBase, sub);
    CALL(Vector_Construct, sub + 0x5c);
    FIELD(uint32_t, sub, 0) = ADDR(ImageList_Vtable);
    FIELD(uint8_t, sub, 0x6c) = 0;
    FIELD(uint32_t, sub, 0x78) = 0;
    FIELD(uint32_t, sub, 0x74) = 0;
    FIELD(uint32_t, sub, 0x70) = 0;
    CALL(Vector_ConstructWithAlloc, sub + 0x7c, &dummy1);
    FIELD(uint32_t, sub, 0) = ADDR(Layout_Vtable);
    CALL(ScrollBar_ConstructBase, sub2);
    FIELD(uint32_t, sub2, 0) = ADDR(DetailScrollBar_Vtable);
    FIELD(uint32_t, self, 0) = ADDR(DuelDetail_Vtable);
    r1 = CALL(String_Construct, str1, (const char *)STR(0x5eb928, "duel/detail/detail.txt"), &dummy1);
    r2 = CALL(String_Construct, str2, (const char *)STR(0x5eb5e0, "Mege/y/"), &dummy2);
    CALL(String_Concat, tmp, r2, r1);
    CALL_THIS(((uint32_t *)FIELD(uint32_t, sub, 0))[0], sub, tmp[0], tmp[1], tmp[2], tmp[3]);
    CALL(String_Tidy, str2, 1);
    CALL(String_Tidy, str1, 1);

    obj = FIELD(uint32_t *, sub, 0x50);
    idx = 2;
    CALL_THIS(((uint32_t *)obj[0])[0], obj, &idx);
    CALL_THIS(((uint32_t *)FIELD(uint32_t, sub, 0))[2], sub, idx, 0xffffffff);
    arr = FIELD(uint32_t *, sub, 0x28);
    arr[idx] = 0;
    tbl = FIELD(uint8_t *, sub, 0x60);
    CALL(DetailScrollBar_Attach, sub2, *(uint32_t *)(tbl + idx * 8 + 4));

    FIELD(uint32_t, self, 0x1bc) = 8;
    FIELD(uint32_t, self, 0x1dc) = (uint32_t)sub2;
    FIELD(uint32_t, self, 0x1c0) = 0x16d;
    FIELD(uint32_t, self, 0x1d4) = 0x101010;
    FIELD(uint32_t, self, 0x1d8) = 0x101010;
    FIELD(uint32_t, self, 0x1c4) = 0xb8;
    FIELD(uint32_t, self, 0x1cc) = 0xffffff;
    FIELD(uint32_t, self, 0x1d0) = 0x7f;
    FIELD(uint32_t, self, 0x1c8) = 0x20e;
    return self;
}
