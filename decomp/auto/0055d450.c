#include "../decomp.h"

/* constructor: builds 4 sub-objects at +4, a member at +0x48, sets vtables and clears fields */
GAME_FN(0x55d450, THISCALL, uint32_t, sub_55d450, (uint32_t self)) {
    CALL_STD(0x5c3e67, self + 4, 0x10, 4, 0x55d4e0, 0x412260);
    CALL_THIS(0x55c2e0, self + 0x48);
    FIELD(uint32_t, self, 0x74) = 0;
    FIELD(uint32_t, self, 0x70) = 0x5da680;
    FIELD(uint32_t, self, 0x7c) = 0;
    FIELD(uint32_t, self, 0x78) = 0;
    FIELD(uint32_t, self, 0) = 0x5da688;
    FIELD(uint8_t, self, 0x44) = 0;
    FIELD(uint8_t, self, 0x45) = 0;
    FIELD(uint8_t, self, 0x80) = 0;
    CALL_THIS(0x55c350, self + 0x48, 0, 0x100, 0x10);
    return self;
}
