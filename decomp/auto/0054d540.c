#include "../decomp.h"

/* waits (infinitely) on the event/handle stored at this+4 */
GAME_FN(0x54d540, THISCALL, uint32_t, Thread_Wait_54d540, (void *self)) {
    return CALL_STD(GAME_VAR(uint32_t, 0x5da1bc), FIELD(uint32_t, self, 0x04), 0xffffffff);
}
