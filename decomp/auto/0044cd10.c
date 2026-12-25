#include "../decomp.h"

GAME_FN(0x44cd10, THISCALL, void, DuelPointer_Destruct, (void *self)) {
    *(uint32_t *)self = ADDR(DuelPointer_Vtable);
}
