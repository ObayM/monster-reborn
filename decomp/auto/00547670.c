#include "../decomp.h"

/* marks the module initialized and registers callback Static_DoNothing */
GAME_FN(0x547670, CDECLCALL, uint32_t, Ime_StaticInit1, (void)) {
    if ((StaticInit_Guard & 1) == 0) {
        StaticInit_Guard |= 1;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
