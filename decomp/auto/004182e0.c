#include "../decomp.h"

/* constructor for a duel object: initialises sub-objects, lazily creates shared font/card resources, then calls 0x418b10 */
GAME_FN(0x4182e0, THISCALL, uint32_t, sub_4182e0, (uint8_t *self, int32_t arg)) {
    uint8_t *edi = self;
    uint8_t *esi;
    uint8_t *p;
    uint8_t *ecx;
    uint8_t tmp16;
    uint8_t tmp15;
    uint32_t old;

    CALL(sub_45cf80, edi, 1);
    esi = edi + 0x54;
    CALL(CardList_EnsureInit, esi);
    FIELD(uint32_t, esi, 0x4) = 0xffffffff;
    FIELD(uint32_t, esi, 0xc) = 0;
    FIELD(uint32_t, esi, 0x8) = 0x5da880;
    FIELD(uint32_t, esi, 0x14) = 0;
    FIELD(uint32_t, esi, 0x10) = 0;
    CALL(ListNode_Init_41a700, esi + 0x18, 0, 0);
    CALL(ListNode_Init_41a700, esi + 0x28, 0, 0);
    CALL(ListNode_Init_41a700, esi + 0x38, 0, 0);
    CALL(ListNode_Init_41a700, esi + 0x48, 0, 0);

    FIELD(uint32_t, edi, 0xac) = 0x5da720;
    old = GAME_VAR(uint32_t, 0x5f33e8);
    GAME_VAR(uint32_t, 0x5f33e8) = old + 1;
    if (old == 0) {
        p = (uint8_t *)CALL(new_54a1d0, 0x8c);
        if (p != NULL) {
            CALL(Ctor_413890, p);
            tmp16 = ORIG_STACK(uint8_t, 0xe);
            CALL(sub_486050, p + 0x7c, &tmp16);
            FIELD(uint32_t, p, 0) = 0x5da45c;
            ecx = p;
        } else {
            ecx = NULL;
        }
        GAME_VAR(uint32_t, 0x5f33ec) = (uint32_t)ecx;
        CALL(sub_413db0, ecx, STR(0x5eb7d4, "duel/font/number.txt"));
    }
    FIELD(uint32_t, edi, 0xb0) = 0;
    FIELD(uint32_t, edi, 0xb4) = 10;
    FIELD(uint32_t, edi, 0) = 0x5da868;

    old = GAME_VAR(uint32_t, 0x5f2fd0);
    GAME_VAR(uint32_t, 0x5f2fd0) = old + 1;
    if (old == 0) {
        p = (uint8_t *)CALL(new_54a1d0, 0x58);
        if (p != NULL) {
            CALL(CardList_EnsureInit, p);
            FIELD(uint32_t, p, 4) = 0;
            CALL(ListNode_Init_41a700, p + 0x8, 0, 0);
            CALL(ListNode_Init_41a700, p + 0x18, 0, 0);
            CALL(ListNode_Init_41a700, p + 0x28, 0, 0);
            CALL(ListNode_Init_41a700, p + 0x38, 0, 0);
            CALL(ListNode_Init_41a700, p + 0x48, 0, 0);
        }
        GAME_VAR(uint32_t, 0x5f2fd4) = (uint32_t)p;

        p = (uint8_t *)CALL(new_54a1d0, 0x8c);
        if (p != NULL) {
            CALL(sub_417f80, p);
            CALL(sub_44c710, p + 0x5c);
            FIELD(uint32_t, p, 0) = 0x5da4b0;
            FIELD(uint8_t, p, 0x6c) = 0;
            FIELD(uint32_t, p, 0x78) = 0;
            FIELD(uint32_t, p, 0x74) = 0;
            FIELD(uint32_t, p, 0x70) = 0;
            tmp15 = ORIG_STACK(uint8_t, 0xf);
            CALL(sub_486050, p + 0x7c, &tmp15);
            FIELD(uint32_t, p, 0) = 0x5da45c;
            ecx = p;
        } else {
            ecx = NULL;
        }
        GAME_VAR(uint32_t, 0x5f2fd8) = (uint32_t)ecx;
        CALL(sub_413db0, ecx, STR(0x5eb870, "duel/card/card.txt"));
    }

    FIELD(uint32_t, edi, 0x30) = 0;
    FIELD(uint32_t, edi, 0x34) = 0;
    FIELD(uint8_t, edi, 0x20) = 1;
    FIELD(uint8_t, edi, 0x21) = 0;
    FIELD(uint8_t, edi, 0x22) = 0;
    FIELD(uint32_t, edi, 0x14) = 0;
    FIELD(uint32_t, edi, 0x18) = 0;
    FIELD(uint32_t, edi, 0x1c) = 0;
    FIELD(uint32_t, edi, 0x28) = 0;
    FIELD(uint32_t, edi, 0x2c) = 0;
    FIELD(uint32_t, edi, 0x40) = 0;
    FIELD(uint32_t, edi, 0x44) = 0x10000;
    FIELD(uint32_t, edi, 0x48) = 0;
    CALL(sub_418b10, edi, arg);
    FIELD(uint32_t, edi, 0xc) = 0x100;
    return (uint32_t)edi;
}
