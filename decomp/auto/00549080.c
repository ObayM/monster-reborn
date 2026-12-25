#include "../decomp.h"

/* forwards a pointer (or, if null, a null argument) to virtual method at vtable offset 0x10 */
GAME_FN(0x549080, THISCALL, uint32_t, Hook_DrawOnDisplaySurface, (void *self, uint32_t param)) {
    uint32_t arg = (param != 0) ? param + 4 : 0;
    uint32_t vtable = FIELD(uint32_t, self, 0);
    uint32_t fn = FIELD(uint32_t, (void *)(uintptr_t)vtable, 0x10);
    return CALL_THIS(fn, self, arg);
}
