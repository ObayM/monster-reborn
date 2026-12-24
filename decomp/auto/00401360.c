#include "../decomp.h"

/* Releases the critical section stored at offset 0x8 of this object */
GAME_FN(0x401360, THISCALL, void, sub_401360, (uint8_t *self)) {
    CALL_STD(GAME_VAR(uint32_t, 0x5da1f8), self + 8);
}
