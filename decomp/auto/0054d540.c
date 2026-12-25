#include "../decomp.h"

/* waits (infinitely) on the event/handle stored at this+4 */
GAME_FN(0x54d540, THISCALL, uint32_t, Thread_Wait, (void *self)) {
    return WIN32(WaitForSingleObject, FIELD(uint32_t, self, 0x04), 0xffffffff);
}
