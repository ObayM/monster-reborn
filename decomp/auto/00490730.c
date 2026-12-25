#include "../decomp.h"

/* sets the object's vtable pointer */
GAME_FN(0x490730, THISCALL, void, Object_SetVTable_490730, (uint32_t *self)) {
    self[0] = STR(0x5dbed0, "$<\\");
}
