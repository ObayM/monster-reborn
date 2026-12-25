#include "../types/std.h"

/* whether any of the refs in the list at self+8 still reports busy: each is asked through
 * its object's vtable, and the first yes comes back with the answer's low byte set to 1 */
GAME_FN(0x40a0a0, THISCALL, uint32_t, EffectList_AnyBusy, (uint8_t *self)) {
    SharedRef *ref = FIELD(SharedRef *, self, 8);
    uint32_t end = FIELD(uint32_t, self, 0xc);
    while ((uint32_t)ref != end) {
        uint32_t busy = VCALL(ref->obj, 4);
        if (busy & 0xff)
            return (busy & ~0xffu) | 1;
        end = FIELD(uint32_t, self, 0xc);
        ++ref;
    }
    return end & ~0xffu;
}
