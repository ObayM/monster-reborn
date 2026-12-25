#include "../decomp.h"

/* ends the process on a fatal error, after showing the error banner if asked to */
GAME_FN(0x5c5f85, CDECLCALL, uint32_t, Crt_FastErrorExit, (uint32_t message)) {
    if (Crt_ErrorMode == 1) CALL(Crt_ErrorBanner);
    CALL(Runtime_ErrorReport, message);
    return WIN32(ExitProcess, 0xff);
}
