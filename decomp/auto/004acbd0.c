#include "../decomp.h"

/* recursively frees every node of a tree/map subtree; guards the set with a critical section kept on the stack */
GAME_FN(0x4acbd0, THISCALL, uint32_t, SurfaceSet_EraseSubtree, (uint32_t this_, uint32_t *node)) {
    uint32_t *guard = (uint32_t *)((uint8_t *)guest_frame() + 0xc);
    uint32_t *next;

    *guard = this_;
    CALL(CritSec_Enter, guard);
    if (node != GAME_VAR(uint32_t *, ADDR(Surface_RegistryNil))) {
        do {
            CALL(SurfaceSet_EraseSubtree, this_, node[2]);   /* node[0] and node[2] are the two child links */
            next = (uint32_t *)node[0];
            CALL(Mem_Free, node);
            node = next;
        } while (next != GAME_VAR(uint32_t *, ADDR(Surface_RegistryNil)));
    }
    return CALL_THIS(AT_CritSec_Leave, guard);
}
