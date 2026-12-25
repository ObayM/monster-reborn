#include "../decomp.h"

GAME_FN(0x565100, CDECLCALL, uint32_t, StaticInit_565100, (void)) {
    uint8_t *flag = &GAME_VAR(uint8_t, StaticInit_Guard);
    if ((*flag & 1) == 0) {
        *flag = (uint8_t)(*flag | 1);
    }
    return CALL(sub_5c387c, (uint32_t)0x4481f0);
}
