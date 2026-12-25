#include "../decomp.h"

/* forwards to the virtual method at vtable offset 0x60 on the object at this+8 */
GAME_FN(0x54b8a0, THISCALL, uint32_t, MovieRef_HasAudio, (uint8_t *self)) {
    uint8_t *obj = *(uint8_t **)(self + 0x8);
    uint32_t vtbl = *(uint32_t *)obj;
    return CALL_THIS(*(uint32_t *)(vtbl + 0x60), obj);
}
