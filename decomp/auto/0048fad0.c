#include "../decomp.h"

/* registers a do-nothing exit callback, once */
GAME_FN(0x48fad0, CDECLCALL, uint32_t, SharedRef_StaticInitModule, (void)) {
    if (!(StaticInit_Guard & 1)) StaticInit_Guard |= 1;
    return CALL(Exit_Register, AT_Static_DoNothing);
}
