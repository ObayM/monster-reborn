#include "../decomp.h"

/* MSVC dynamic initializer: marks the tree's init guard and registers a do-nothing exit callback */
GAME_FN(0x54ad90, CDECLCALL, uint32_t, Tree_StaticInit4, (void)) {
    if ((StaticInit_Guard & 1) == 0)
        StaticInit_Guard |= 1;
    return CALL(Exit_Register, AT_Static_DoNothing);
}
