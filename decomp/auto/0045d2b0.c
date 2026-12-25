#include "../decomp.h"

/* registers the teardown of the global set with the C library's atexit */
GAME_FN(0x45d2b0, CDECLCALL, uint32_t, ObjectList_RegisterSetExit, (void)) {
    return CALL(Exit_Register, AT_ObjectList_DestructSet);
}
