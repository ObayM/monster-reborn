#include "../decomp.h"

/* puts the old unhandled exception filter back */
GAME_FN(0x5ca23c, CDECLCALL, uint32_t, RestoreExceptionFilter_5ca23c, (void)) {
    return WIN32(SetUnhandledExceptionFilter, GAME_VAR(uint32_t, 0xa53b44));
}
