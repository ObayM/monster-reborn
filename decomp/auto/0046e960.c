#include "../decomp.h"

/* constructor for a deck detail bar UI object (sets vtable 0x5db888, builds "Mege/y/" + "deck_c/detail_bar.txt" string, sets layout fields) */
GAME_FN(0x46e960, THISCALL, uint32_t, DeckDetailBar_Ctor, (uint8_t *self)) {
    uint32_t tmp1[4];
    uint32_t tmp2[4];
    uint32_t obj1[4];
    uint32_t obj2[4];
    uint32_t c1 = 0, c2 = 0;
    uint8_t b1 = ORIG_STACK(uint8_t, 0x11);
    uint8_t b2 = ORIG_STACK(uint8_t, 0x12);
    uint8_t b3 = ORIG_STACK(uint8_t, 0x13);
    uint32_t A, B = 0, D = 0;
    uint8_t *sub = self + 0x64;
    uint32_t r1, r2, o;
    uint32_t *vt;

    CALL(ListNode_Init_477730, self + 4, 0, 0);
    FIELD(uint32_t, self, 0x20) = 0;
    FIELD(uint32_t, self, 0x18) = 0;
    FIELD(uint32_t, self, 0x1c) = 0;
    FIELD(uint32_t, self, 0x14) = 0;
    FIELD(uint32_t, self, 0x2c) = 0xffffffff;
    FIELD(uint32_t, self, 0x34) = 0xffffffff;
    FIELD(uint32_t, self, 0x00) = 0x5daa60;
    FIELD(uint32_t, self, 0x28) = 0;
    FIELD(uint8_t, self, 0x3c) = 0;
    FIELD(uint32_t, self, 0x40) = 0x10;
    FIELD(uint32_t, self, 0x44) = 0x10;
    FIELD(uint32_t, self, 0x48) = 0x10;
    FIELD(uint32_t, self, 0x4c) = 0x80;
    FIELD(uint8_t, self, 0x50) = 0;
    FIELD(uint32_t, self, 0x58) = 0;
    FIELD(uint32_t, self, 0x5c) = 0x70;
    FIELD(uint32_t, self, 0x54) = 0;

    o = CALL(sub_41c370);
    CALL(ListNode_Init_477730, (uint32_t)tmp1, o, 0);
    CALL(sub_41c0c0, (uint32_t)self, tmp1[0], tmp1[1], tmp1[2], tmp1[3]);

    CALL(sub_417f80, (uint32_t)sub);
    CALL(sub_44c710, (uint32_t)(sub + 0x5c));
    FIELD(uint32_t, sub, 0x00) = 0x5da4b0;
    FIELD(uint8_t, sub, 0x6c) = 0;
    FIELD(uint32_t, sub, 0x78) = 0;
    FIELD(uint32_t, sub, 0x74) = 0;
    FIELD(uint32_t, sub, 0x70) = 0;
    CALL(sub_486050, (uint32_t)(sub + 0x7c), (uint32_t)&b1);
    FIELD(uint32_t, sub, 0x00) = 0x5da45c;
    FIELD(uint32_t, self, 0x00) = 0x5db888;

    r1 = CALL(String_Construct, (uint32_t)obj1, STR(0x5ec460, "deck_c/detail_bar.txt"), (uint32_t)&b2);
    r2 = CALL(String_Construct, (uint32_t)obj2, STR(0x5eb5e0, "Mege/y/"), (uint32_t)&b3);
    CALL(StrCopyAppend_40eed0, (uint32_t)tmp2, r2, r1);

    vt = (uint32_t *)FIELD(uint32_t, sub, 0x00);
    CALL_THIS(vt[0], (uint32_t)sub, tmp2[0], tmp2[1], tmp2[2], tmp2[3]);

    CALL(RefString_Release, (uint32_t)obj2, 1);
    CALL(RefString_Release, (uint32_t)obj1, 1);

    o = CALL(sub_417f40, (uint32_t)sub, 0);
    vt = (uint32_t *)*(uint32_t *)o;
    CALL_THIS(vt[0x38 / 4], o, (uint32_t)&c1, (uint32_t)&D);

    A = 2;
    o = FIELD(uint32_t, sub, 0x50);
    vt = (uint32_t *)*(uint32_t *)o;
    CALL_THIS(vt[0], o, (uint32_t)&A);

    vt = (uint32_t *)FIELD(uint32_t, sub, 0x00);
    CALL_THIS(vt[8 / 4], (uint32_t)sub, A, 0xffffffff);

    FIELD(uint32_t, FIELD(uint32_t, sub, 0x28), A * 4) = 0;

    o = FIELD(uint32_t, FIELD(uint32_t, sub, 0x60), A * 8 + 4);
    vt = (uint32_t *)*(uint32_t *)o;
    CALL_THIS(vt[0x38 / 4], o, (uint32_t)&c2, (uint32_t)&B);

    FIELD(uint32_t, self, 0x40) = B;
    FIELD(uint32_t, self, 0x44) = B;
    FIELD(uint32_t, self, 0x48) = D;
    FIELD(uint32_t, self, 0x4c) = 0x6e;
    FIELD(uint32_t, self, 0x60) = 0x13;
    FIELD(uint8_t, self, 0x50) = 0;
    FIELD(uint32_t, self, 0x14) = 0xbf;
    FIELD(uint32_t, self, 0x1c) = 0x187;
    return (uint32_t)self;
}
