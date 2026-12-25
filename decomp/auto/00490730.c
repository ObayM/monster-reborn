#include "../decomp.h"

/* sets the vtable of the thread base */
GAME_FN(0x490730, THISCALL, void, Music_ConstructBase, (uint32_t *self)) {
    *self = ADDR(Music_BaseVtable);
}
