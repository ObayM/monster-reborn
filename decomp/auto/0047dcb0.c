#include "../decomp.h"

/* compares the 16-bit values returned for the first word of two objects */
GAME_FN(0x47dcb0, CDECLCALL, uint32_t, CompareFirstWords_47dcb0, (const uint32_t *a, const uint32_t *b)) {
    uint32_t va = CALL(GetWord_402540, *a) & 0xffffu;
    uint32_t vb = CALL(GetWord_402540, *b) & 0xffffu;
    return va - vb;
}
