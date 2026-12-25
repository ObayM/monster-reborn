#include "../types/win_app.h"

GAME_FN(0x496680, THISCALL, uint32_t, Lockable_Leave, (Lockable *self)) {
    return WIN32(LeaveCriticalSection, &self->section);
}
