#include "../decomp.h"

/* Destructor: sets vtable to 0x5dcdf8 and destroys array of 16 objects at offset 0x48 */
GAME_FN(0x566300, THISCALL, uint32_t, KeyBindings_Destruct, (void *self)) {
    FIELD(uint32_t, self, 0) = 0x5dcdf8;
    return CALL(Array_DestructEach, (char *)self + 0x48, 0x10, 0x58, AT_Vector_FreeEntries);
}
