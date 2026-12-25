#include "../decomp.h"

/* wrapper that invokes the callback/dispatcher at Exit_Register with pointer ScreenObject_DestructSet */
GAME_FN(0x45ce60, CDECLCALL, uint32_t, ScreenObject_RegisterSetExit, (void)) {
    return CALL(Exit_Register, AT_ScreenObject_DestructSet);
}
