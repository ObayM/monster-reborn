#include "../types/win_app.h"

GAME_FN(0x496670, THISCALL, uint32_t, Lockable_Enter, (Lockable *self)) {
    return WIN32(EnterCriticalSection, &self->section);
}
