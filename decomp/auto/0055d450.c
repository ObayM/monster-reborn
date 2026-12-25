#include "../decomp.h"

/* constructor: builds 4 sub-objects at +4, a member at +0x48, sets vtables and clears fields */
GAME_FN(0x55d450, THISCALL, uint32_t, sub_55d450, (uint32_t self)) {
    CALL(Array_ForEachStride, self + 4, 0x10, 4, AT_ListNode_InitDefault_55d4e0, AT_SharedRef_Dtor_412260);
    CALL(sub_55c2e0, self + 0x48);
    FIELD(uint32_t, self, 0x74) = 0;
    FIELD(uint32_t, self, 0x70) = STR(0x5da680, "`'A");
    FIELD(uint32_t, self, 0x7c) = 0;
    FIELD(uint32_t, self, 0x78) = 0;
    FIELD(uint32_t, self, 0) = 0x5da688;
    FIELD(uint8_t, self, 0x44) = 0;
    FIELD(uint8_t, self, 0x45) = 0;
    FIELD(uint8_t, self, 0x80) = 0;
    CALL(SetFields_55c350, self + 0x48, 0, 0x100, 0x10);
    return self;
}
