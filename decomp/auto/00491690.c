#include "../decomp.h"

/* sets a one-time initialization flag and passes a callback to 0x5c387c */
GAME_FN(0x491690, CDECLCALL, uint32_t, sub_491690, (void)) {
    uint8_t *flag = &GAME_VAR(uint8_t, StaticInit_Guard);
    if ((*flag & 1) == 0) {
        *flag = (uint8_t)(*flag | 1);
    }
    return CALL(sub_5c387c, 0x4481f0);
}
