#include "../decomp.h"

/* sets bit 0 of the global flag at StaticInit_Guard and calls Exit_Register with Static_DoNothing */
GAME_FN(0x54a190, THISCALL, uint32_t, Memory_StaticInit3, (void *self)) {
    uint8_t flags = StaticInit_Guard;
    if ((flags & 1) == 0) {
        StaticInit_Guard = (uint8_t)(flags | 1);
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
