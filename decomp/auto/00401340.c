#include "../decomp.h"

/* initializes a lock/object and enters its critical section, returning pointer to member at 0x254 */
GAME_FN(0x401340, THISCALL, uint32_t, sub_401340, (uint32_t self)) {
    CALL(DropOld_401370, self);
    CALL_STD(GAME_VAR(uint32_t, 0x5da1fc), self + 0x8);
    return self + 0x254;
}
