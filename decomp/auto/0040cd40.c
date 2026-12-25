#include "../decomp.h"

/* registers a callback once, guarding with a global flag byte */
GAME_FN(0x40cd40, CDECLCALL, uint32_t, sub_40cd40, (void)) {
    uint8_t *flag = &GAME_VAR(uint8_t, StaticInit_Guard);
    if ((*flag & 1) == 0) {
        *flag |= 1;
    }
    return CALL(sub_5c387c, 0x4481f0);
}
