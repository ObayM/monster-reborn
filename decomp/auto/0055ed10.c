#include "../decomp.h"

/* If this->field_4 is NULL returns 1; otherwise calls its handler with (field_4, out_slot) and returns the updated slot value when the handler returns 0 */
GAME_FN(0x55ed10, THISCALL, uint32_t, Sound_GetVolume, (void *self)) {
    uint32_t *slot = (uint32_t *)((uint8_t *)guest_frame() + 0);
    uint32_t obj;
    *slot = (uint32_t)self;
    obj = *(uint32_t *)((uint8_t *)self + 4);
    if (obj == 0) {
        return 1;
    }
    {
        uint32_t vtable = *(uint32_t *)obj;
        uint32_t r = CALL_THIS(*(uint32_t *)(vtable + 0x18), vtable, obj, (uint32_t)slot);
        return (r == 0) ? *slot : 0;
    }
}
