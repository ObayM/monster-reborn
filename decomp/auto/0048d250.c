#include "../decomp.h"

/* returns whether the byte at offset 0x0c of the object at 0x5f3400 is nonzero */
GAME_FN(0x48d250, CDECLCALL, uint32_t, sub_48d250_48d250, (void)) {
    uint8_t *p = (uint8_t *)GAME_VAR(uint32_t, 0x5f3400);
    return FIELD(uint8_t, p, 0x0c) != 0;
}
