#include "../decomp.h"

/* destructor: installs the vtable and releases the critical section at offset 4 */
GAME_FN(0x496650, THISCALL, uint32_t, sub_496650, (uint32_t *self)) {
    self[0] = 0x5dc188;
    return CALL_STD(GAME_VAR(uint32_t, 0x5da200), self + 1);
}
