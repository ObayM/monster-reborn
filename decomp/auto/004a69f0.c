#include "../decomp.h"

/* clears a byte flag and a dword at fixed game globals */
GAME_FN(0x4a69f0, CDECLCALL, void, sub_4a69f0, (void)) {
    GAME_VAR(uint8_t, 0x5f6d60) = 0;
    GAME_VAR(uint32_t, 0x5f6d64) = 0;
}
