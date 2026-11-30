#include "../decomp.h"

/* thiscall wrapper: calls 0x439c90 with (a1, a2, a3+4, 5, 299), then 0x439e50 with (a3, a2) */
GAME_FN(0x439fb0, THISCALL, void, sub_439fb0, (uint32_t self, uint32_t a1, uint32_t a2, uint32_t a3)) {
    CALL_THIS(0x439c90, self, a1, a2, a3 + 4, 5, 0x12b);
    CALL_THIS(0x439e50, self, a3, a2);
}
