#include "../decomp.h"

/* destructor: installs the vtable and releases the critical section at offset 4 */
GAME_FN(0x496650, THISCALL, uint32_t, Lockable_Destruct, (uint32_t *self)) {
    self[0] = STR(0x5dc188, "0fI");
    return WIN32(DeleteCriticalSection, self + 1);
}
