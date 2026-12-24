#include "../decomp.h"

/* calls inner object's virtual method at vtable+0x38 with two local stack slots and returns the second slot */
GAME_FN(0x4801e0, THISCALL, uint32_t, sub_4801e0, (void *self)) {
    void *inner = FIELD(void *, self, 4);
    uint32_t fn = FIELD(uint32_t, *(void **)inner, 0x38);
    uint8_t *frame = (uint8_t *)guest_frame();
    CALL_THIS(fn, inner, frame + 4, frame + 0);
    return *(uint32_t *)(frame + 0);
}
