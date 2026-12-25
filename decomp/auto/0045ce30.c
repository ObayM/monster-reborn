#include "../decomp.h"

/* runs two initialization helpers in sequence */
GAME_FN(0x45ce30, CDECLCALL, uint32_t, ScreenObject_StaticInit, (void)) {
    CALL(ScreenObject_ConstructSet);
    return CALL(ScreenObject_RegisterSetExit);
}
