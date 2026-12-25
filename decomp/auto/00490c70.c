#include "../decomp.h"

/* checks an object retrieved from a base-adjusted this pointer and forwards the value to a virtual method */
GAME_FN(0x490c70, THISCALL, uint32_t, Music_SetFrequency, (uint8_t *self, uint32_t value)) {
    uint32_t adjusted = (uint32_t)(uintptr_t)self - *(uint32_t *)(self - 4);
    uint32_t *obj = *(uint32_t **)((uint8_t *)(uintptr_t)adjusted - 0x18);

    if (obj == NULL) {
        return 1;
    }

    if (((value > 99u) && (value < 0x186a1u)) || (value == 0)) {
        uint32_t *vtbl = *(uint32_t **)obj;
        uint32_t result = CALL_STD(*(uint32_t *)((uint8_t *)vtbl + 0x44), obj, value);
        if (result == 0) {
            return 0;
        }
    }

    return 2;
}
