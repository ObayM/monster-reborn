#include "../decomp.h"

/* forwards one argument to virtual method slot 1 of the object stored at this+8 */
GAME_FN(0x54b810, THISCALL, uint32_t, MovieRef_SetVolume, (void *self, uint32_t arg)) {
    uint32_t obj = FIELD(uint32_t, self, 8);
    uint32_t vtbl = FIELD(uint32_t, (void *)obj, 0);
    uint32_t fn = FIELD(uint32_t, (void *)vtbl, 0x34);
    return CALL_THIS(fn, (void *)obj, arg);
}
