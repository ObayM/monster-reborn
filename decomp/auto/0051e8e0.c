#include "../decomp.h"

/* adds two RGB colors with each channel clamped to 255, and sets alpha to 255 */
GAME_FN(0x51e8e0, THISCALL, uint32_t, Color32_AddSat, (uint8_t *self, uint8_t *other)) {
    uint32_t sum2 = self[2] + other[2];
    if (sum2 > 0xff) sum2 = 0xff;

    uint32_t sum1 = self[1] + other[1];
    if (sum1 > 0xff) sum1 = 0xff;

    uint32_t sum0 = self[0] + other[0];
    if (sum0 > 0xff) sum0 = 0xff;

    self[2] = (uint8_t)sum2;
    self[1] = (uint8_t)sum1;
    self[0] = (uint8_t)sum0;
    self[3] = 0xff;
    return (uint32_t)(uintptr_t)self;
}
