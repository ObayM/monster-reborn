#include "../decomp.h"

/* Screen position of one of the slot marks, x in the low half. */
GAME_FN(0x449ca0, CDECLCALL, uint64_t, FieldView_GetMarkPos, (int32_t index)) {
    uint32_t x, y;

    if (index < 0) {
        x = 0x41;
        y = 0x48;
    } else {
        uint32_t half = (uint32_t)index >> 1;

        if (index & 1) {
            int32_t beyond = (int32_t)half - 9;
            x = (beyond < 0 ? 0u : (uint32_t)beyond) * 50 + 0x41;
            y = (half > 9 ? 9 : half) * 50 + 0x48;
        } else {
            int32_t along = (int32_t)half + 1;
            int32_t beyond = along - 9;
            x = (along > 9 ? 9u : (uint32_t)along) * 50 + 0x41;
            y = (beyond < 0 ? 0u : (uint32_t)beyond) * 50 + 0x48;
        }
    }

    return ((uint64_t)y << 32) | x;
}
