#include "../decomp.h"

/* marks a one-time init flag and registers a callback */
GAME_FN(0x55d420, CDECLCALL, uint32_t, sub_55d420, (void)) {
    uint8_t *flag = &GAME_VAR(uint8_t, StaticInit_Guard);
    if ((*flag & 1) == 0) {
        *flag = (uint8_t)(*flag | 1);
    }
    return CALL(sub_5c387c, 0x4481f0);
}
