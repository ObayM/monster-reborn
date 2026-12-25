#include "../decomp.h"

/* the file's empty static initializer */
GAME_FN(0x486c70, CDECLCALL, uint32_t, ScrollBar_StaticInit, (void)) {
    if (!(StaticInit_Guard & 1)) StaticInit_Guard |= 1;
    return CALL(Exit_Register, AT_Static_DoNothing);
}
