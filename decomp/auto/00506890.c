#include "../decomp.h"

/* Per-byte saturating subtract of *other (BGR) from *self (RGB), so the source channels come in swapped */
GAME_FN(0x506890, THISCALL, uint8_t *, Pixel32_SubSatSwapped, (uint8_t *self, uint8_t *other)) {
    uint32_t r = (uint16_t)((uint32_t)self[0] - (uint32_t)other[2]);
    uint32_t g = (uint16_t)((uint32_t)self[1] - (uint32_t)other[1]);
    uint32_t b = (uint16_t)((uint32_t)self[2] - (uint32_t)other[0]);

    /* a negative byte wraps to 0xff.. and clamps to 0 */
    if (r > 0xff) r = 0;
    if (g > 0xff) g = 0;
    if (b > 0xff) b = 0;

    self[0] = (uint8_t)r;
    self[1] = (uint8_t)g;
    self[2] = (uint8_t)b;
    self[3] = 0;
    return self;
}
