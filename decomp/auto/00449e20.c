#include "../decomp.h"

/* checks whether two fields of the object pointed to by global 0x5f3248 are equal */
GAME_FN(0x449e20, CDECLCALL, uint32_t, sub_449e20, (void)) {
    uint32_t base = GAME_VAR(uint32_t, 0x5f3248);
    return FIELD(uint32_t, base, 0x30) == FIELD(uint32_t, base, 0x0c);
}
