#include "../decomp.h"

GAME_FN(0x5675d0, CDECLCALL, void, Card_Swap, (uint32_t *a, uint32_t *b)) {
    uint32_t t = *a;
    *a = *b;
    *b = t;
}
