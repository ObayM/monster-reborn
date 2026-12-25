#include "../decomp.h"

/* marks the module initialized and registers an empty exit callback */
GAME_FN(0x401d70, CDECLCALL, uint32_t, CardData_StaticInit, (void)) {
    if ((StaticInit_Guard & 1) == 0)
        StaticInit_Guard |= 1;
    return CALL(Exit_Register, AT_Static_DoNothing);
}
