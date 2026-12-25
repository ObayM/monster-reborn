#include "../decomp.h"

/* sets a flag byte on the object and returns 0 */
GAME_FN(0x41f2a0, THISCALL, uint32_t, CardPicture_MarkDirty, (uint32_t *self)) {
    *(uint8_t *)((uint8_t *)self + 0x88) = 1;
    return 0;
}
