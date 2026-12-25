#include "../decomp.h"

/* destructor: only restores the base vtable */
GAME_FN(0x54b7c0, THISCALL, void, MovieBase_Destruct, (void *self)) {
    *(uint32_t *)self = ADDR(MovieBase_Vtable);
}
