#include "../decomp.h"

/* one-time cleanup guarded by a flag; clears a global object and its related fields */
GAME_FN(0x5480c0, CDECLCALL, void, Cleanup_5480c0, (void)) {
    uint8_t flags = GAME_VAR(uint8_t, 0xa3ee08);
    if ((flags & 1) == 0) {
        uint32_t value = GAME_VAR(uint32_t, 0xa3ee14);
        GAME_VAR(uint8_t, 0xa3ee08) = (uint8_t)(flags | 1);
        CALL_CDECL(0x54a2d0, value);
        GAME_VAR(uint32_t, 0xa3ee14) = 0;
        GAME_VAR(uint32_t, 0xa3ee18) = 0;
        GAME_VAR(uint32_t, 0xa3ee1c) = 0;
    }
}
