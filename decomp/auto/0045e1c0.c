#include "../pixels.h"

/* std::map-style upper_bound: the first node whose key (at +0xc) is greater than *key, or the head node */
GAME_FN(0x45e1c0, THISCALL, uint32_t *, ObjectSet_UpperBound, (uint32_t *self, uint32_t *key)) {
    uint32_t lock;

    CALL(CritSec_Enter, &lock);
    uint32_t *head = (uint32_t *)self[1];
    uint32_t *node = (uint32_t *)FIELD(uint32_t, head, 4);
    uint32_t *nil = (uint32_t *)ObjectSet_Nil;
    uint32_t *result = head;
    if (node != nil) {
        do {
            if (*key < FIELD(uint32_t, node, 0xc)) {
                result = node;
                node = (uint32_t *)FIELD(uint32_t, node, 0);
            } else {
                node = (uint32_t *)FIELD(uint32_t, node, 8);
            }
        } while (node != nil);
    }
    CALL_THIS(AT_CritSec_Leave, &lock);
    return result;
}
