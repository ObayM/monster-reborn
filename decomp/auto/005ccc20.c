#include "../decomp.h"

/* runs a scripted callback between two marker calls when a mode flag selects it */
GAME_FN(0x5ccc20, CDECLCALL, uint32_t, Crt_ErrorBanner, (void)) {
    uint32_t result = Crt_ErrorMode;
    if (result == 1 || (result == 0 && Crt_AppType == 1)) {
        CALL(Runtime_ErrorReport, 0xfc);
        uint32_t handler = GAME_VAR(uint32_t, 0xa53c68);
        if (handler != 0) {
            CALL_CDECL(handler);
        }
        result = CALL(Runtime_ErrorReport, 0xff);
    }
    return result;
}
