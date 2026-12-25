#include "../decomp.h"

/* recursively erases all nodes of a tree/map; locks a global guard object on the stack */
GAME_FN(0x4acbd0, THISCALL, uint32_t, SurfaceSet_EraseSubtree, (uint32_t this_, uint32_t *node)) {
    uint32_t *lock = (uint32_t *)((uint8_t *)guest_frame() + 0xc);
    uint32_t *next;
    *lock = this_;
    CALL(CritSec_Enter, lock);
    if (node != GAME_VAR(uint32_t *, ADDR(Surface_RegistryNil))) {
        do {
            CALL(SurfaceSet_EraseSubtree, this_, node[2]);
            next = (uint32_t *)node[0];
            CALL(Mem_Free, node);
            node = next;
        } while (next != GAME_VAR(uint32_t *, ADDR(Surface_RegistryNil)));
    }
    return CALL_THIS(AT_CritSec_Leave, lock);
}
