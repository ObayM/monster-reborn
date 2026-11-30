#include "../decomp.h"

/* swaps the 32-bit values pointed to by a and b */
GAME_FN(0x5675d0, CDECLCALL, void, SwapDwords_5675d0, (uint32_t *a, uint32_t *b)) {
    uint32_t t = *a;
    *a = *b;
    *b = t;
}
