#include "../decomp.h"

/* sets a one-time flag byte and registers a callback function */
GAME_FN(0x560330, CDECLCALL, uint32_t, sub_560330, (void)) {
    uint8_t *flag = &GAME_VAR(uint8_t, 0xa585a8);
    if ((*flag & 1) == 0) {
        *flag |= 1;
    }
    return CALL_CDECL(0x5c387c, 0x4481f0);
}
