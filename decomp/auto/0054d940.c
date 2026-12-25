#include "../types/surface.h"

/* A shared reference to a new surface holding a copy of this one. */
GAME_FN(0x54d940, THISCALL, uint32_t, Surface_CopyShared, (Surface *self, uint32_t outAddr)) {
    uint8_t *frame = (uint8_t *)guest_frame();

    *(uint32_t *)(frame + 0x0c) = 0;
    *(uint32_t *)(frame + 0x14) = CALL(Surface_MakeNew);

    /* a reference of our own on the frame that holds the copy first, so a failure leaves nothing behind */
    *(uint32_t *)(frame + 0x10) = ADDR(LayerRef_Vtable);
    *(uint32_t *)(frame + 0x1c) = (uint32_t)(frame + 0x10);
    *(uint32_t *)(frame + 0x18) = (uint32_t)(frame + 0x10);

    /* the size of this surface, remembered for the new one */
    VCALL(self, SURFACE_GET_SIZE, frame + 0x8, frame + 0x4);

    uint32_t obj = *(uint32_t *)(frame + 0x14);
    VCALL((Surface *)obj, SURFACE_CREATE_CLEARED, *(uint32_t *)(frame + 0x8), *(uint32_t *)(frame + 0x4), 0);

    obj = *(uint32_t *)(frame + 0x14);
    VCALL((Surface *)obj, SURFACE_DRAW, self, 0, 0, 0, 0, 0);

    uint32_t out = outAddr;
    uint32_t next = *(uint32_t *)(frame + 0x18);
    *(uint32_t *)(out + 0x0) = ADDR(LayerRef_Vtable);
    if (next != 0) {
        *(uint32_t *)(out + 0x8) = (uint32_t)(frame + 0x10);
        uint32_t prev = *(uint32_t *)(frame + 0x1c);
        *(uint32_t *)(out + 0xc) = prev;
        *(uint32_t *)(prev + 0x8) = out;
        next = *(uint32_t *)(frame + 0x18);
        *(uint32_t *)(frame + 0x1c) = out;
    } else {
        *(uint32_t *)(out + 0x8) = 0;
        *(uint32_t *)(out + 0xc) = 0;
    }

    obj = *(uint32_t *)(frame + 0x14);
    *(uint32_t *)(frame + 0x0c) = 1;
    *(uint32_t *)(out + 0x4) = obj;
    *(uint32_t *)(frame + 0x10) = ADDR(LayerRef_Vtable);

    /* the frame reference lets go again: out is what keeps the copy alive */
    if (next != 0) {
        if (next == (uint32_t)(frame + 0x10)) {
            if (obj != 0) {
                VCALL((Surface *)obj, SURFACE_DELETE, 1);
            }
        } else {
            uint32_t prev = *(uint32_t *)(frame + 0x1c);
            *(uint32_t *)(next + 0xc) = prev;
            *(uint32_t *)(prev + 0x8) = *(uint32_t *)(frame + 0x18);
        }
    }
    return out;
}
