#include "../decomp.h"

/* Sets bit 0 of a global flag and registers callback 0x4481f0 with 0x5c387c */
GAME_FN(0x54a370, CDECLCALL, uint32_t, sub_54a370, (void)) {
    uint8_t flag = GAME_VAR(uint8_t, 0x00a585a8);
    if ((flag & 1) == 0) {
        GAME_VAR(uint8_t, 0x00a585a8) = flag | 1;
    }
    return CALL_CDECL(0x5c387c, 0x4481f0);
}
