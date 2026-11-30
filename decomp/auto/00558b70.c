#include "../decomp.h"

/* zeroes a byte flag and a dword counter/pointer in the global state */
GAME_FN(0x558b70, CDECLCALL, uint32_t, ClearState_558b70, (void)) {
    GAME_VAR(uint8_t, 0xa52eb0) = 0;
    GAME_VAR(uint32_t, 0xa52eb4) = 0;
    return 0;
}
