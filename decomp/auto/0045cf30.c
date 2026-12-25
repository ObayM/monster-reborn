#include "../decomp.h"

/* the sort list's exit handler, registered with the C library's atexit */
GAME_FN(0x45cf30, CDECLCALL, uint32_t, ScreenObject_RegisterSortListExit, (void)) {
    return CALL(Exit_Register, (uint32_t)AT_ScreenObject_DestructSortList);
}
