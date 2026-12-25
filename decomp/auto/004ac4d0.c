#include "../pixels.h"

/* std::map/set-style erase(first, last): clears the whole tree when the range is begin..end, else erases one node at a time */
GAME_FN(0x4ac4d0, THISCALL, uint32_t *, SurfaceSet_EraseRange, (uint32_t *self, uint32_t *result, uint32_t first, uint32_t last)) {
    uint32_t lock, unused;
    uint32_t *head = (uint32_t *)self[1];
    if (self[3] != 0 && first == head[0] && last == (uint32_t)head) {
        uint32_t node, next;
        CALL(CritSec_Enter, &lock);
        node = ((uint32_t *)self[1])[1];
        CALL(CritSec_Enter, &last);
        if (node != Surface_RegistryNil) {
            do {
                CALL(SurfaceSet_EraseSubtree, self, ((uint32_t *)node)[2]);
                next = ((uint32_t *)node)[0];
                CALL(Mem_Free, node);
                node = next;
            } while (next != Surface_RegistryNil);
        }
        CALL_THIS(AT_CritSec_Leave, &last);
        ((uint32_t *)self[1])[1] = Surface_RegistryNil;
        head = (uint32_t *)self[1];
        self[3] = 0;
        head[0] = (uint32_t)head;
        head = (uint32_t *)self[1];
        head[2] = (uint32_t)head;
        head = (uint32_t *)self[1];
        *result = head[0];
        CALL_THIS(AT_CritSec_Leave, &lock);
        return result;
    }
    while (first != last) {
        uint32_t old = first;
        CALL(SurfaceSet_IterNext, &first);
        CALL(SurfaceSet_Erase, self, &unused, old);
    }
    *result = first;
    return result;
}
