#include "../decomp.h"

/* sets bit 0 of global StaticInit_Guard if clear, then calls Exit_Register with Static_DoNothing */
GAME_FN(0x5c1150, CDECLCALL, uint32_t, Sfx_StaticInit3, (void)) {
    uint8_t cl = StaticInit_Guard;
    if ((cl & 1) == 0) {
        StaticInit_Guard = (uint8_t)(cl | 1);
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
