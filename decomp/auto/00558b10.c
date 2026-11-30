#include "../decomp.h"

/* zeroes two globals (a byte flag and a dword counter) */
GAME_FN(0x558b10, CDECLCALL, void, ClearFlags_558b10, (void)) {
    GAME_VAR(uint8_t, 0xa52ec0) = 0;
    GAME_VAR(uint32_t, 0xa52ec4) = 0;
}
