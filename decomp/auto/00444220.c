#include "../decomp.h"

/* checks whether the field at offset 0x44 of the object pointed to by global 0x5f3234 equals 2 */
GAME_FN(0x444220, CDECLCALL, uint32_t, sub_444220, (void)) {
    uint8_t *p = (uint8_t *)GAME_VAR(uint32_t, 0x5f3234);
    return FIELD(uint32_t, p, 0x44) == 2;
}
