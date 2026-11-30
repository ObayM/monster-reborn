#include "../decomp.h"

/* returns cached flag at this+0x31, otherwise queries the sub-object at this+0x34 */
GAME_FN(0x483420, THISCALL, uint32_t, sub_483420, (int self)) {
    if (*(volatile uint8_t *)(self + 0x31) != 0) {
        return 1;
    }
    return CALL_THIS(0x483150, self, (uint32_t)(self + 0x34));
}
