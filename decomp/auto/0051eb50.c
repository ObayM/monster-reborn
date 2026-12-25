#include "../decomp.h"

/* per-channel unsigned difference of two RGB triplets, clamping negatives to 0, then alpha set to 0xff */
GAME_FN(0x51eb50, THISCALL, void, Color32_SubSatBgr, (uint8_t *self, uint8_t *other)) {
    uint16_t blue = (uint16_t)(self[0] - other[0]);
    uint16_t green = (uint16_t)(self[1] - other[1]);
    uint16_t red = (uint16_t)(self[2] - other[2]);
    if (blue > 0xff) blue = 0;
    if (green > 0xff) green = 0;
    if (red > 0xff) red = 0;
    self[1] = (uint8_t)green;
    self[0] = (uint8_t)blue;
    self[2] = (uint8_t)red;
    self[3] = 0xff;
}
