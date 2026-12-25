#include "../decomp.h"

/* marks the module initialized and registers callback Static_DoNothing */
GAME_FN(0x547670, CDECLCALL, uint32_t, Ime_StaticInit1, (void)) {
    uint8_t guard = StaticInit_Guard;
    if ((guard & 1) == 0) {
        StaticInit_Guard = guard | 1;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
