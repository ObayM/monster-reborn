#include "../decomp.h"

/* stores a value at offset 0x14 of an object returned by the allocator/getter at getptd_5c6db3 */
GAME_FN(0x5c3bf5, CDECLCALL, uint32_t, sub_5c3bf5, (uint32_t param_1)) {
    uint32_t obj = CALL(getptd_5c6db3);
    *(uint32_t *)(obj + 0x14) = param_1;
    return obj;
}
