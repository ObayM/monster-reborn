#include "../decomp.h"

GAME_FN(0x5458c0, THISCALL, uint32_t, Pace_EstimateFps, (uint8_t *self)) {
    uint32_t idx = *(uint32_t *)(self + 0x118);

    if (idx < 0x10) {
        return 0;
    }

    if (idx < 0x20) {
        uint32_t diff = *(uint32_t *)(self + idx * 4 + 0x14)
                      - *(uint32_t *)(self + idx * 4 - 0x28);
        if (diff == 0) {
            return 0;
        }
        return ((diff >> 1) + 0x3a98u) / diff;
    }

    uint32_t prev = (idx - 1) & 0x1f;
    uint32_t cur = idx & 0x1f;
    uint32_t diff = *(uint32_t *)(self + prev * 4 + 0x18)
                  - *(uint32_t *)(self + cur * 4 + 0x18);
    if (diff == 0) {
        return 0;
    }
    return ((diff >> 1) + 0x7918u) / diff;
}
