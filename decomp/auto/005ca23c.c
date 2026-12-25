#include "../decomp.h"

/* puts the old unhandled exception filter back */
GAME_FN(0x5ca23c, CDECLCALL, uint32_t, Crt_RestoreExceptionFilter, (void)) {
    return WIN32(SetUnhandledExceptionFilter, Crt_OldExceptionFilter);
}
