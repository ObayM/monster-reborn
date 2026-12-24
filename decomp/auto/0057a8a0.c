#include "../decomp.h"

/* checks side/bitfield eligibility, returning 0 or 1 */
GAME_FN(0x57a8a0, CDECLCALL, uint32_t, sub_57a8a0_57a8a0, (uint8_t *p1, uint32_t param2)) {
    uint32_t low = param2 & 0xffu;
    uint32_t idx = (param2 >> 8) & 0xffu;

    if (low == ((uint32_t)p1[2] & 1u)) {
        return 0;
    }
    if (idx >= 5) {
        return 0;
    }

    uint32_t word = (uint32_t)*(uint16_t *)p1;
    uint32_t pushed = ((uint32_t)(uintptr_t)p1 & 0xffff0000u) | (word & 0xffffu);
    uint32_t r = CALL_CDECL(0x4025d0, pushed);
    if ((r & 0xffffu) == 0x16u) {
        uint32_t r2 = CALL_CDECL(0x56c460, low, idx);
        if (r2 != 0) {
            return 0;
        }
    }

    uint32_t sidebit = low & 1u;
    uint32_t value = FIELD(uint32_t, (uint8_t *)0xa55d74, idx * 144u + sidebit * 3396u);
    return (value & 0xfffu) != 0;
}
