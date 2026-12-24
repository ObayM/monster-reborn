#include "../decomp.h"

GAME_FN(0x54c760, THISCALL, uint32_t, sub_54c760, (uint8_t *self)) {
    uint32_t slot = (uint32_t)self;
    uint8_t *obj = *(uint8_t **)(self + 0x1ac);

    if (obj == NULL) {
        return 0;
    }

    uint32_t vtable = *(uint32_t *)obj;
    uint32_t fn = *(uint32_t *)(vtable + 0x18);
    uint32_t result = CALL_STD(fn, (uint32_t)obj, (uint32_t)&slot);

    return (result & 0xffffff00u) | (uint32_t)(slot == 1);
}
