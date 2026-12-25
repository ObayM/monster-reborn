#include "../decomp.h"

/* checks bit 0 of byte at offset 2 against condition 0x51, returning whether the signed result is positive */
GAME_FN(0x5b5a00, CDECLCALL, uint32_t, CheckStatus_5b5a00, (uint32_t obj)) {
    uint32_t bit = *(uint8_t *)(obj + 2) & 1;
    uint32_t result = CALL(Field_CountActive, bit, 0x51);
    return ((int32_t)result > 0) ? 1u : 0u;
}
