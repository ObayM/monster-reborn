#include "../decomp.h"

GAME_FN(0x5bf1c0, STDCALL, int *, Cursor_GetHandOffset, (int *out, uint32_t flag)) {
    int a = GAME_VAR(int, ADDR(CardArt_FullWidth));
    int b = GAME_VAR(int, ADDR(CardArt_FullHeight));
    int mul = 1;
    int add = -1;
    if (flag == (GAME_VAR(uint32_t, ADDR(Duel_Seats)) & 1)) {
        mul = -1;
        add = 0;
    }
    int x = (a / 2) / 2;
    int y = (b / 2) / 2;
    out[0] = (x + add) * mul;
    out[1] = (y + add) * mul;
    return out;
}
