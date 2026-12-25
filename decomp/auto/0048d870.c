#include "../pixels.h"
#include "../types/tutorial.h"

/* picks the current balloon entry and draws its picture, but only while the lock is set and no transition runs */
GAME_FN(0x48d870, THISCALL, uint32_t, Tutorial_Draw, (Tutorial *self, Surface *surface)) {
    uint32_t lock = self->lock;
    if (lock == 0) {
        return lock;
    }
    uint8_t *transition = (uint8_t *)(uintptr_t)DuelTransition_Instance;
    if (transition[4] != 0 || FIELD(uint32_t, transition, 0xc) != 0) {
        return lock;
    }

    /* the helper fills this slot with which entry to draw */
    uint32_t *slot = (uint32_t *)((uint8_t *)guest_frame() + 4);
    *slot = lock - 1;

    void *helper = self->back.list.ref.obj;
    uint32_t *helper_vtbl = *(uint32_t **)helper;
    CALL_THIS(helper_vtbl[0], helper, slot);

    uint32_t chosen = *slot;
    uint32_t back_vtbl = FIELD(uint32_t, self, 0x20);
    CALL_THIS(FIELD(uint32_t, (uint8_t *)(uintptr_t)back_vtbl, 8), (uint8_t *)self + 0x20, chosen, 0xffffffff);

    uint32_t *entries = (uint32_t *)(uintptr_t)FIELD(uint32_t, self, 0x48);
    entries[*slot] = 0;

    OwnedPtr *images = (OwnedPtr *)self->back.list.images.first;
    void *image = images[*slot].ptr;
    return VCALL(surface, SURFACE_DRAW, image, 0, 0, 0, 0, 0);
}
