#include "../decomp.h"

/* sets a one-time init flag at 0xa585a8 and registers callback 0x4481f0 with sub_5c387c */
GAME_FN(0x4a6cf0, CDECLCALL, uint32_t, sub_4a6cf0, (void)) {
    uint8_t *flag = &GAME_VAR(uint8_t, 0xa585a8);
    if ((*flag & 1) == 0) {
        *flag = *flag | 1;
    }
    return CALL_CDECL(0x5c387c, 0x4481f0);
}
