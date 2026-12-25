#include "../decomp.h"

/* sets bit 0 of a global init flag if clear, then registers a callback with the game */
GAME_FN(0x4936f0, CDECLCALL, uint32_t, WinApp_StaticInit3, (void)) {
    uint8_t cl = StaticInit_Guard;
    if ((cl & 1) == 0) {
        StaticInit_Guard = cl | 1;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
