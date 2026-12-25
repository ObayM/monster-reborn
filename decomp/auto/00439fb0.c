#include "../decomp.h"

/* prepares data via 0x439c90, then runs Checksum4 on the result and returns its value */
GAME_FN(0x439fb0, THISCALL, uint32_t, sub_439fb0, (uint32_t self, uint32_t a1, uint32_t a2, uint32_t a3)) {
    CALL(sub_439c90, self, a1, a2, a3 + 4, 5, 0x12b);
    return CALL(Checksum4_439e50, a3, a2);
}
