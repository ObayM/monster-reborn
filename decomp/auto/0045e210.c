#include "../decomp.h"

/* sets a one-time init flag and registers callback 0x4481f0 */
GAME_FN(0x45e210, CDECLCALL, uint32_t, Register_45e210, (void)) {
    uint8_t *flag = &GAME_VAR(uint8_t, StaticInit_Guard);
    if ((*flag & 1) == 0) {
        *flag = (uint8_t)(*flag | 1);
    }
    return CALL(sub_5c387c, 0x4481f0);
}
