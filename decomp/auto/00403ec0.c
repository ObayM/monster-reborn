#include "../decomp.h"

/* if not in state 6 and sub_44b980 is 0, and param equals !(flag & 1), post event 0x10000042 */
GAME_FN(0x403ec0, CDECLCALL, void, sub_403ec0, (uint32_t param_1)) {
    if (CALL_CDECL(0x44b9b0) == 0) {
        if (CALL_CDECL(0x44b980) == 0) {
            uint8_t b = GAME_VAR(uint8_t, 0xa54e5c);
            if (param_1 == (uint32_t)((uint8_t)~b & 1)) {
                CALL_CDECL(0x5c03d0, 0x10000042, 0);
            }
        }
    }
}
