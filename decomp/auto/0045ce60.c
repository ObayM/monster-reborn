#include "../decomp.h"

/* registers ScreenObject_DestructSet to run at exit */
GAME_FN(0x45ce60, CDECLCALL, uint32_t, ScreenObject_RegisterSetExit, (void)) {
    return CALL(Exit_Register, AT_ScreenObject_DestructSet);
}
