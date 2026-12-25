#include "../decomp.h"

static void DeckInit_helper_44c730(uint8_t *edi, uint8_t alloc_byte) {
    CALL(sub_4182e0, edi, 0);
    FIELD(uint32_t, edi, 0xb8) = 0;
    FIELD(uint32_t, edi, 0) = 0x5dac94;
    FIELD(uint32_t, edi, 0xc) = 0x100;
    FIELD(uint8_t, edi, 4) = 0;
    {
        uint32_t old = GAME_VAR(uint32_t, 0x5f3020);
        GAME_VAR(uint32_t, 0x5f3020) = old + 1;
        if (old == 0) {
            uint8_t *p = (uint8_t *)CALL(new_54a1d0, 0x8c);
            uint8_t *ecx;
            if (p != NULL) {
                CALL(Ctor_413890, p);
                FIELD(uint8_t, p, 0x7c) = alloc_byte;
                CALL(RefString_Release, p + 0x7c, 0);
                FIELD(uint32_t, p, 0) = 0x5da45c;
                ecx = p;
            } else {
                ecx = NULL;
            }
            GAME_VAR(uint32_t, 0x5f3024) = (uint32_t)ecx;
            CALL(sub_413db0, ecx, (const char *)STR(0x5eba20, "duel/card/deck.txt"));
        }
    }
}

/* constructor for a deck-holder object: three card-list members each lazily creating a shared deck-text loader */
GAME_FN(0x44c730, THISCALL, uint8_t *, DeckHolder_Ctor, (uint8_t *self)) {
    uint8_t alloc_byte = ORIG_STACK(uint8_t, 0xf);
    FIELD(uint8_t, self, 0) = alloc_byte;
    FIELD(uint32_t, self, 4) = 0;
    FIELD(uint32_t, self, 8) = 0;
    FIELD(uint32_t, self, 0xc) = 0;
    CALL(Array_ForEachStride, self + 0x10, 0x10, 0x10, AT_ListNode_InitDefault_41def0, AT_SharedRef_Dtor_40c330);
    CALL(Array_ForEachStride, self + 0x110, 0x10, 5, AT_ListNode_InitDefault_41def0, AT_SharedRef_Dtor_40c330);
    DeckInit_helper_44c730(self + 0x160, alloc_byte);
    DeckInit_helper_44c730(self + 0x220, alloc_byte);
    DeckInit_helper_44c730(self + 0x2e0, alloc_byte);
    CALL(sub_43d090, self + 0x3a0);
    return self;
}
