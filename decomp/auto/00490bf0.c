#include "../decomp.h"

GAME_FN(0x490bf0, THISCALL, uint32_t, Music_IsPlaying, (uint8_t *self)) {
    uint32_t base = FIELD(uint32_t, self, -0x5c);
    uint32_t inner = FIELD(uint32_t, (void *)base, 4);
    uint32_t obj_addr = inner + (uint32_t)self - 0x5c;
    uint32_t vtbl = *(uint32_t *)obj_addr;
    uint32_t result = CALL_THIS(*(uint32_t *)(vtbl + 0x24), (void *)obj_addr);

    if ((int32_t)result >= 0 &&
        FIELD(uint8_t, self, -0x55) == 0 &&
        FIELD(uint32_t, self, -0x18) != 0) {
        return 1;
    }
    return 0;
}
