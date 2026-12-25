#include "../decomp.h"

/* terminates the process after optional cleanup on fatal error */
GAME_FN(0x5c5f85, CDECLCALL, uint32_t, Crt_FastErrorExit, (uint32_t param)) {
    if (Crt_ErrorMode == 1) {
        CALL(Crt_ErrorBanner);
    }
    CALL(Runtime_ErrorReport, param);
    return WIN32(ExitProcess, 0xffu);
}
