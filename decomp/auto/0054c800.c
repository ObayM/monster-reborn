#include "../decomp.h"

/* invokes the interface at this+0x1bc with a pointer to a self slot and returns the updated value, or -1 */
GAME_FN(0x54c800, THISCALL, uint32_t, Movie_GetVolume, (uint32_t self)) {
    uint32_t *slot = (uint32_t *)((uint8_t *)guest_frame() + 0);
    uint32_t obj;

    *slot = self;
    obj = *(uint32_t *)(self + 0x1bc);
    if (obj == 0) {
        return 0xffffffffu;
    }
    CALL_STD(*(uint32_t *)(*(uint32_t *)obj + 0x20), obj, (uint32_t)slot);
    return *slot;
}
