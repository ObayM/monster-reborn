#include "../decomp.h"

/* constructor: allocates a 4-byte object (vtable 0x5dc8e4) and stores it with an ownership flag */
GAME_FN(0x546cb0, THISCALL, uint32_t, sub_546cb0_546cb0, (uint32_t *self)) {
    uint32_t *obj = (uint32_t *)CALL_CDECL(0x54a1d0, 4);
    if (obj) {
        *obj = 0x5dc8e4;
    } else {
        obj = NULL;
    }
    FIELD(uint8_t, self, 4) = (obj != NULL);
    FIELD(uint32_t *, self, 8) = obj;
    FIELD(uint32_t, self, 0) = 0x5dc8e0;
    return (uint32_t)self;
}
