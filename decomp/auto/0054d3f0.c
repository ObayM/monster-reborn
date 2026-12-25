#include "../decomp.h"

/* Sets a one-time global flag and passes 0x4481f0 to the registrar at 0x5c387c. */
GAME_FN(0x54d3f0, CDECLCALL, uint32_t, sub_54d3f0, (void)) {
    uint8_t *flag = &GAME_VAR(uint8_t, StaticInit_Guard);
    if ((*flag & 1) == 0) {
        *flag |= 1;
    }
    return CALL(sub_5c387c, 0x4481f0);
}
