#include "../decomp.h"

/* initializes two state fields and forwards a masked complement of a 16-bit value to a helper */
GAME_FN(0x43c750, THISCALL, uint32_t, sub_43c750, (uint8_t *self)) {
    uint16_t firstOut;
    uint32_t outPtr = CALL_THIS(0x418b50, self, &firstOut);
    uint16_t uVar1 = *(uint16_t *)outPtr;
    uint32_t temp = ((uint32_t)ORIG_STACK(uint16_t, 0x6)) << 16;

    FIELD(uint32_t, self, 0x18) = 8;
    temp = (temp & 0xffff0000u) | (uint32_t)uVar1;

    FIELD(uint32_t, self, 0x1c) = 0;

    uint32_t eaxVal = ~temp;
    uint32_t edx = (eaxVal ^ temp) & 0x7fffu;
    edx ^= eaxVal;

    temp = (temp & 0xffff0000u) | ((uint32_t)edx & 0xffffu);

    return CALL_THIS(0x4189d0, self, (uint16_t *)&temp);
}
