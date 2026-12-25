#include "../decomp.h"

/* puts the old unhandled exception filter back */
GAME_FN(0x5ca23c, CDECLCALL, uint32_t, RestoreExceptionFilter_5ca23c, (void)) {
    return CALL_STD(GAME_VAR(uint32_t, 0x5da0f8), GAME_VAR(uint32_t, 0xa53b44));
}
