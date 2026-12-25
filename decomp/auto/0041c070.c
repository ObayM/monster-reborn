#include "../decomp.h"

/* stores two values into fields at 0x18 and 0x20 of the object */
GAME_FN(0x41c070, THISCALL, uint32_t, Control_SetPosition, (void *self, uint32_t a, uint32_t b)) {
    FIELD(uint32_t, self, 0x18) = a;
    FIELD(uint32_t, self, 0x20) = b;
    return a;
}
