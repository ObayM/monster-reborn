#include "../decomp.h"

/* returns a zero-extended byte field at offset 0x31 of the object held in global 0x5f33fc */
GAME_FN(0x4834c0, CDECLCALL, uint32_t, sub_4834c0, (void)) {
    uint32_t obj = GAME_VAR(uint32_t, 0x5f33fc);
    return *(uint8_t *)(obj + 0x31);
}
