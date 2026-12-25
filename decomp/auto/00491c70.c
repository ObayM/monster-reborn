#include "../decomp.h"

/* gives an object the vtable of the AudioReader virtual base */
GAME_FN(0x491c70, THISCALL, void, AudioReader_ConstructBase, (void *self)) {
    *(uint32_t *)self = ADDR(AudioReader_BaseVtable);
}
