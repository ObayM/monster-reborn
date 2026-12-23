#include "../decomp.h"

/* triggers a message when two state checks both return zero and the flag matches the complement of a global byte */
GAME_FN(0x403dd0, CDECLCALL, void, sub_403dd0, (uint32_t param_1)) {
    if (CALL_CDECL(0x44b9b0) == 0) {
        if (CALL_CDECL(0x44b980) == 0) {
            uint32_t expected = (~(uint32_t)GAME_VAR(uint8_t, 0xa54e5c)) & 1;
            if (param_1 == expected) {
                CALL_CDECL(0x5c03d0, 0x1000004e, 0);
            }
        }
    }
}
