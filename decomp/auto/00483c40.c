#include "../decomp.h"

/* returns nonzero when both flag bytes at offsets 0x14 and 0x04 are set */
GAME_FN(0x483c40, THISCALL, uint32_t, DuelEndBanner_IsActive, (uint8_t *self)) {
    if (FIELD(uint8_t, self, 0x14) != 0 && FIELD(uint8_t, self, 0x04) != 0)
        return 1;
    return 0;
}
