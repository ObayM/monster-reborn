#include "../decomp.h"

/* computes (arg / 1000) * *(*(adjusted_this - 0x10) + 8), with this-adjustor at this-4 */
GAME_FN(0x492430, THISCALL, int32_t, sub_492430, (uint8_t *self, int32_t arg)) {
    uint8_t *adj = self - *(int32_t *)(self - 4);
    uint8_t *obj = *(uint8_t **)(adj - 0x10);
    int32_t q = arg / 1000;
    return q * *(int32_t *)(obj + 8);
}
