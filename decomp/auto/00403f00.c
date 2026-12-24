#include "../decomp.h"

/* checks two global states and a flag byte, then calls a handler */
GAME_FN(0x403f00, CDECLCALL, void, sub_403f00, (uint32_t param_1)) {
    if (CALL_CDECL(0x44b9b0) == 0) {
        if (CALL_CDECL(0x44b980) == 0) {
            uint32_t flag = (~GAME_VAR(uint8_t, 0xa54e5c)) & 1;
            if (param_1 == flag) {
                CALL_CDECL(0x5c03d0, 0, 0);
            }
        }
    }
}
