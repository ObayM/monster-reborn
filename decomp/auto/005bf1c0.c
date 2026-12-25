#include "../decomp.h"

/* writes a two-component offset (x, y) into out, based on a parity flag; returns out */
GAME_FN(0x5bf1c0, STDCALL, int *, sub_5bf1c0, (int *out, uint32_t flag)) {
    int a = GAME_VAR(int, 0x5f2ffc);
    int b = GAME_VAR(int, 0x5f3000);
    int mul = 1;
    int add = -1;
    if (flag == (GAME_VAR(uint32_t, Duel_Seats) & 1)) {
        mul = -1;
        add = 0;
    }
    int x = (a / 2) / 2;
    int y = (b / 2) / 2;
    out[0] = (x + add) * mul;
    out[1] = (y + add) * mul;
    return out;
}
