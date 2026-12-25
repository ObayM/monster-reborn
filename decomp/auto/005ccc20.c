#include "../decomp.h"

/* runs a scripted callback between two marker calls when a mode flag selects it */
GAME_FN(0x5ccc20, CDECLCALL, uint32_t, Crt_ErrorBanner, (void)) {
    uint32_t eax = Crt_ErrorMode;
    if (eax == 1 || (eax == 0 && Crt_AppType == 1)) {
        CALL(Runtime_ErrorReport, 0xfc);
        uint32_t fn = GAME_VAR(uint32_t, 0xa53c68);
        if (fn != 0) {
            CALL_CDECL(fn);
        }
        eax = CALL(Runtime_ErrorReport, 0xff);
    }
    return eax;
}
