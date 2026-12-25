#include "../decomp.h"

/* sets a one-time initialization flag and registers a callback */
GAME_FN(0x47cbb0, CDECLCALL, uint32_t, sub_47cbb0, (void)) {
    uint8_t *flag = &GAME_VAR(uint8_t, StaticInit_Guard);
    if ((*flag & 1) == 0) {
        *flag |= 1;
    }
    return CALL(sub_5c387c, 0x4481f0);
}
