#include "../decomp.h"

GAME_FN(0x4a9bf0, THISCALL, uint32_t, Surface_StaticInitRegistry, (uint32_t self)) {
    CALL(Surface_ConstructRegistry, self);
    return CALL_THIS(AT_Surface_RegisterRegistryExit, self);
}
