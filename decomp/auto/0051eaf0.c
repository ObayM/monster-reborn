#include "../decomp.h"

/* Subtracts three byte channels from another color, clamping negative differences to zero, and sets the fourth byte to 0xff */
GAME_FN(0x51eaf0, THISCALL, uint8_t *, Color_SubClamped_51eaf0, (uint8_t *self, uint8_t *other)) {
    uint16_t d2 = (uint16_t)((uint16_t)self[2] - (uint16_t)other[2]);
    if (d2 > 0xffu) {
        d2 = 0;
    }

    uint16_t d1 = (uint16_t)((uint16_t)self[1] - (uint16_t)other[1]);
    if (d1 > 0xffu) {
        d1 = 0;
    }

    uint16_t d0 = (uint16_t)((uint16_t)self[0] - (uint16_t)other[0]);
    if (d0 > 0xffu) {
        d0 = 0;
    }

    self[1] = (uint8_t)d1;
    self[2] = (uint8_t)d2;
    self[0] = (uint8_t)d0;
    self[3] = 0xff;

    return self;
}
