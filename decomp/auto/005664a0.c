#include "../types/keys.h"

/* one of the keys set for this action went down */
GAME_FN(0x5664a0, THISCALL, uint8_t, Keys_IsPressed, (GameKeys *self, int32_t idx)) {
    if (self->disabled != 0)
        return 0;
    uint32_t *entry = (uint32_t *)FIELD(uint32_t, self, idx * 0x10 + 0x4c);
    while (entry != (uint32_t *)FIELD(uint32_t, self, idx * 0x10 + 0x50)) {
        uint32_t *pair = (uint32_t *)entry[1];
        uint32_t device = pair[0];
        uint32_t key = pair[1];
        if ((VCALL(device, 0xc, key) & 0xff) != 0)
            return 1;
        entry += 2;
    }
    return 0;
}
