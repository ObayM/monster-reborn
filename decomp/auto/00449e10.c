#include "../decomp.h"

GAME_FN(0x449e10, CDECLCALL, void, sub_449e10, (void)) {
    uint8_t *p = (uint8_t *)GAME_VAR(uint32_t, 0x5f3248);
    FIELD(uint32_t, p, 0x30) = FIELD(uint32_t, p, 0x08);
}
