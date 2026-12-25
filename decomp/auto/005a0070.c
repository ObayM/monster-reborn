#include "../decomp.h"

/* calls Table_FindKey with three args and returns 8 if the result is nonzero, else 0 */
GAME_FN(0x5a0070, CDECLCALL, uint32_t, sub_5a0070, (uint32_t a, uint32_t b, uint32_t c)) {
    uint32_t r = CALL(Table_FindKey, a, b, c);
    return r != 0 ? 8 : 0;
}
