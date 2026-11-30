#include "../decomp.h"

/* sets slot param_1's count and computes its clamped offset from the global at 0x5f2ffc */
GAME_FN(0x45c600, CDECLCALL, void, sub_45c600_45c600, (int32_t idx, int32_t count)) {
    int32_t half = GAME_VAR(int32_t, 0x5f2ffc) / 2;
    int32_t v = (half + 8) * count;
    if (v > 0x200) {
        v = 0x200;
    }
    FIELD(int32_t, (void *)0x5f32c8, idx * 4) = count;
    FIELD(int32_t, (void *)0x5f32d0, idx * 4) = v - half;
}
