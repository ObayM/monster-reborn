#include "../types/std.h"

GAME_FN(0x477c20, THISCALL, uint32_t, SharedRef_GetObject, (SharedRef *self)) {
    return (uint32_t)self->obj;
}
