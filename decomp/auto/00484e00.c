#include "../decomp.h"

/* constructor: constructs the base subobject at +0x10 then installs this class's vtable */
GAME_FN(0x484e00, THISCALL, void, MovieScreen_Destruct, (void *self)) {
    CALL(MovieRef_Destruct, (uint8_t *)self + 0x10);
    FIELD(uint32_t, self, 0) = ADDR(Screen_BaseVtable);
}
