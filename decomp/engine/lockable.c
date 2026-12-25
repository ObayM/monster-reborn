/* Processor level and critical sections */
#include "../types/win_app.h"

GAME_EMPTY_INIT(0x496530, Processor_StaticInit1)

/* what the processor can do: 1 is older than a Pentium, 2 has no MMX, 3 has it, 4 has conditional moves too.
 * The original asks the processor, but everything made since 1997 is a 4 */
GAME_FN(0x496560, CDECLCALL, uint32_t, Processor_GetLevel, (void)) {
    if (!Processor_Level)
        Processor_Level = 4;
    return Processor_Level;
}

GAME_EMPTY_INIT(0x4965e0, Processor_StaticInit2)

/* constructor: installs vtable at +0x0 and initializes a critical section at +0x4, returns this */
GAME_FN(0x496610, THISCALL, uint32_t *, Lockable_Construct, (uint32_t *self)) {
    self[0] = ADDR(Lockable_Vtable);
    WIN32(InitializeCriticalSection, self + 1);
    return self;
}

GAME_DELETE(0x496630, Lockable_Delete, Lockable_Destruct)

/* destructor: installs the vtable and releases the critical section at offset 4 */
GAME_FN(0x496650, THISCALL, uint32_t, Lockable_Destruct, (Lockable *self)) {
    self->vtbl = ADDR(Lockable_Vtable);
    return WIN32(DeleteCriticalSection, &self->section);
}

GAME_FN(0x496670, THISCALL, uint32_t, Lockable_Enter, (Lockable *self)) {
    return WIN32(EnterCriticalSection, &self->section);
}

GAME_FN(0x496680, THISCALL, uint32_t, Lockable_Leave, (Lockable *self)) {
    return WIN32(LeaveCriticalSection, &self->section);
}

GAME_EMPTY_INIT(0x496730, CanvasRef_StaticInit)
