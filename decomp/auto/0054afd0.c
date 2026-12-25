#include "../decomp.h"

/* reports two "just turned on" transition flags and latches the current input states */
GAME_FN(0x54afd0, THISCALL, void, Mouse_TakeNewPresses, (void *self, uint8_t *outA, uint8_t *outB)) {
    uint8_t *p = (uint8_t *)self;
    uint8_t v;

    if (p[7] == 0 && p[5] != 0)
        v = 1;
    else
        v = 0;
    *outA = v;

    if (p[6] == 0 && p[4] != 0)
        v = 1;
    else
        v = 0;
    *outB = v;

    v = p[5];
    p[7] = v;
    v = p[4];
    p[6] = v;
}
