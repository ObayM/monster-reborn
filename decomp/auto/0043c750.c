#include "../decomp.h"

/* initializes two state fields and forwards a masked complement of a 16-bit value to a helper */
GAME_FN(0x43c750, THISCALL, uint32_t, Pile_StartFlip, (uint8_t *self)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t outPtr = CALL(CardView_GetSpot, self, (uint16_t *)(frame + 6));
    uint16_t value = *(uint16_t *)outPtr;

    FIELD(uint32_t, self, 0x18) = 8;
    FIELD(uint16_t, frame, 8) = value;
    uint16_t high = FIELD(uint16_t, frame, 0xa);
    FIELD(uint32_t, self, 0x1c) = 0;

    uint32_t temp = ((uint32_t)high << 16) | (uint32_t)value;
    uint32_t inv = ~temp;
    uint32_t edx = ((inv ^ temp) & 0x7fffu) ^ inv;

    FIELD(uint16_t, frame, 8) = (uint16_t)edx;
    return CALL(CardView_MoveTo, self, (uint16_t *)(frame + 8));
}
