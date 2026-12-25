#include "../decomp.h"

GAME_FN(0x477c20, THISCALL, uint32_t, SharedRef_GetObject, (uint32_t *self)) {
    return self[1];
}
