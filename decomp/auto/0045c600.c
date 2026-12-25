#include "../decomp.h"

/* sets slot param_1's count and computes its clamped offset from the global at CardArt_FullWidth */
GAME_FN(0x45c600, CDECLCALL, void, Hand_SetCardCount, (int32_t idx, int32_t count)) {
    int32_t half = CardArt_FullWidth / 2;
    int32_t v = (half + 8) * count;
    if (v > 0x200) {
        v = 0x200;
    }
    FIELD(int32_t, (void *)ADDR(Hand_CardCount), idx * 4) = count;
    FIELD(int32_t, (void *)ADDR(Hand_Width), idx * 4) = v - half;
}
