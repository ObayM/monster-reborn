#include "../decomp.h"

/* subtracts three byte channels from another color, clamping negative differences to zero, and sets the fourth byte to 0xff */
GAME_FN(0x51eaf0, THISCALL, uint8_t *, Color32_SubSat, (uint8_t *self, uint8_t *other)) {
    uint16_t diff2 = (uint16_t)(self[2] - other[2]);
    if (diff2 > 0xff) diff2 = 0;

    uint16_t diff1 = (uint16_t)(self[1] - other[1]);
    if (diff1 > 0xff) diff1 = 0;

    uint16_t diff0 = (uint16_t)(self[0] - other[0]);
    if (diff0 > 0xff) diff0 = 0;

    self[1] = (uint8_t)diff1;
    self[2] = (uint8_t)diff2;
    self[0] = (uint8_t)diff0;
    self[3] = 0xff;
    return self;
}
