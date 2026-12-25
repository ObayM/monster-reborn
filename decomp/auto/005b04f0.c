#include "../decomp.h"

/* Checks a computed state; when that returns -1, returns a random value using a byte from one of two table entries. */
GAME_FN(0x5b04f0, CDECLCALL, int32_t, sub_5b04f0, (uint32_t param_1)) {
    uint32_t r = CALL(Slot_CardScan, 0x1u - param_1);
    if (r == 0xffffffffu) {
        uint32_t idx = (0xffffffffu - param_1) & 1u;
        uint32_t n = *(uint8_t *)(Player_HandCount + idx * 0x0d44u);
        return (int32_t)CALL(Rand_Range, n);
    }
    return (int32_t)r;
}
