#include "../decomp.h"

/* checks state and packet size to raise one of two UI/message errors */
GAME_FN(0x403d70, CDECLCALL, void, sub_403d70, (uint32_t a, int32_t b)) {
    if (CALL_CDECL(0x44b9b0) == 0) {
        if (CALL_CDECL(0x44b980) == 0) {
            uint8_t inverted = (uint8_t)~GAME_VAR(uint8_t, 0xa54e5c);
            if (a == (uint32_t)(inverted & 1)) {
                if (b == 0x40) {
                    CALL_CDECL(0x5c03d0, 0x10000031u, 0);
                    return;
                }
            } else if (b == 0x80) {
                CALL_CDECL(0x5c03d0, 0x10000056u, 0);
            }
        }
    }
}
