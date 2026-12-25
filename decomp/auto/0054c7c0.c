#include "../decomp.h"

/* Gets a 64-bit value from the object at this+0x1ac and returns it divided by 10000, or -1 if absent */
GAME_FN(0x54c7c0, THISCALL, uint32_t, Movie_GetPosition, (void *self)) {
    uint32_t obj = FIELD(uint32_t, self, 0x1ac);
    if (obj == 0) {
        return 0xffffffffu;
    }
    uint32_t vtable = *(uint32_t *)obj;
    uint8_t *buf = (uint8_t *)guest_frame();
    uint32_t method = *(uint32_t *)(vtable + 0x20);
    CALL_STD(method, obj, (uint32_t)buf);
    uint32_t hi = *(uint32_t *)(buf + 4);
    uint32_t lo = *(uint32_t *)buf;
    return CALL(Crt_DivideI64, lo, hi, 0x2710u, 0);
}
