#include "../decomp.h"

/* advances a small state/counter (clamped to 2) and resets sub-state fields when it drops below 1 */
GAME_FN(0x462c30, THISCALL, uint32_t, SortPanel_NextPage, (uint8_t *self)) {
    int32_t v = *(int32_t *)(self + 0xbc) + 1;
    if (v >= 2) {
        v = 2;
    }
    *(int32_t *)(self + 0xbc) = v;
    if (v < 1) {
        uint32_t ret = CALL(SortPanel_BuildButtons, self);
        *(uint32_t *)(self + 0xc0) = 0;
        *(uint32_t *)(self + 0xc4) = 1;
        return ret;
    }
    return (uint32_t)v;
}
