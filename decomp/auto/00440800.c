#include "../decomp.h"

/* clears two 0xb8-spaced flag bytes starting at this+0xec */
GAME_FN(0x440800, THISCALL, uint8_t *, PositionDialog_ClearCardFlags, (uint8_t *self)) {
    uint8_t *p = self + 0xec;
    int n = 2;
    do {
        *p = 0;
        p += 0xb8;
        n--;
    } while (n != 0);
    return p;
}
