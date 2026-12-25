#include "../decomp.h"

/* sets the object's vtable pointer */
GAME_FN(0x490730, THISCALL, void, Music_ConstructBase, (uint32_t *self)) {
    self[0] = ADDR(Music_BaseVtable);
}
