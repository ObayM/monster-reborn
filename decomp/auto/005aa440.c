#include "../decomp.h"

/* calls a checker, then forwards a global triple plus param to 0x5aa180; returns 1 on success */
GAME_FN(0x5aa440, CDECLCALL, uint32_t, sub_5aa440, (uint32_t param_1)) {
    if (CALL_CDECL(0x5beed0) != 0) {
        uint32_t a = GAME_VAR(uint32_t, 0xa55044);
        uint32_t b = GAME_VAR(uint32_t, 0xa55048);
        uint32_t c = GAME_VAR(uint32_t, 0xa5504c);
        if (CALL_CDECL(0x5aa180, a, b, c, param_1) != 0) {
            return 1;
        }
    }
    return 0;
}
