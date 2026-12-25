#include "../decomp.h"

/* sets the object's vtable pointer */
GAME_FN(0x491c70, THISCALL, void, AudioReader_ConstructBase, (void *self)) {
    *(uint32_t *)self = ADDR(AudioReader_BaseVtable);
}
