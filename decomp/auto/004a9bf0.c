#include "../decomp.h"

/* calls one method on the object, then tail-calls another routine */
GAME_FN(0x4a9bf0, THISCALL, uint32_t, Surface_StaticInitRegistry, (uint32_t self)) {
    (void)CALL(Surface_ConstructRegistry, self);
    return CALL_THIS(AT_Surface_RegisterRegistryExit, self);
}
