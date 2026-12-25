#include "../types/win_app.h"

/* destructor: installs the vtable and releases the critical section at offset 4 */
GAME_FN(0x496650, THISCALL, uint32_t, Lockable_Destruct, (Lockable *self)) {
    self->vtbl = ADDR(Lockable_Vtable);
    return WIN32(DeleteCriticalSection, &self->section);
}
