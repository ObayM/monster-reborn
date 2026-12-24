#include "../decomp.h"

/* sets a one-time flag and registers callback 0x4481f0 with 0x5c387c */
GAME_FN(0x565100, CDECLCALL, uint32_t, sub_565100, (void)) {
    uint8_t *flag = &GAME_VAR(uint8_t, 0xa585a8);
    if ((*flag & 1) == 0) {
        *flag = (uint8_t)(*flag | 1);
    }
    return CALL_CDECL(0x5c387c, (uint32_t)0x4481f0);
}
