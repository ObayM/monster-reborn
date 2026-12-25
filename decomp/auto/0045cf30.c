#include "../decomp.h"

/* passes a function pointer to Exit_Register (callback registration); returns its result */
GAME_FN(0x45cf30, CDECLCALL, uint32_t, ScreenObject_RegisterSortListExit, (void)) {
    return CALL(Exit_Register, (uint32_t)AT_ScreenObject_DestructSortList);
}
